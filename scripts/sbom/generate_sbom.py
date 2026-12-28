"""
Generate the mikroSDK Software Bill of Materials (CycloneDX 1.6 + SPDX 2.3, JSON).

Component inventory lives in sbom/components.yaml. Versions are read from the
vendored sources, so updating a library only requires touching the YAML when a
component is added/removed or its version macro moves.

Usage:
    # Release - write both SBOMs (scripts/package.py runs this right before packing)
    python scripts/sbom/generate_sbom.py --version 2.21.0 --out-dir sbom --validate

    # Already released SDK - generate from an extracted mikrosdk.7z instead of this checkout
    python scripts/sbom/generate_sbom.py --root extracted/mikroSDK_v2/src --out-dir sbom_out --validate

    # Pull request guard - verify the inventory still matches the repository
    python scripts/sbom/generate_sbom.py --check
"""

import os, re, sys, json, uuid, fnmatch, hashlib, argparse, subprocess
from datetime import datetime, timezone

import yaml

REPO_ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
DEFAULT_CONFIG = os.path.join(REPO_ROOT, 'sbom', 'components.yaml')
TOOL_NAME = 'mikrosdk-sbom-generator'
TOOL_VERSION = '1.0.0'

## Foreign copyright/licence notices are searched for with this pattern
NOTICE_PATTERN = r'SPDX-License-Identifier|copyright *(\(c\)|©|[0-9]{4})'
## Lines matching this are first-party notices
FIRST_PARTY_PATTERN = re.compile(r'mikro|COPYRIGHT_YEAR', re.IGNORECASE)

## Source files that end up as object files in a library
SOURCE_SUFFIXES = ('.c', '.cc', '.cpp', '.s', '.S')
## CMake calls that create a library target
LIBRARY_PATTERN = re.compile(r'^\s*(?:mikrosdk_)?add_library\s*\(\s*([\w.]+)', re.MULTILINE)

class SbomError(Exception):
    pass

def slug(text):
    return re.sub(r'[^A-Za-z0-9.-]+', '-', text).strip('-').lower()

def walk_components(components, parent_version=None):
    """Yield (component, version or SbomError) for every component, depth first."""
    for comp in components or []:
        try:
            version = resolve_version(comp, parent_version)
        except SbomError as e:
            version = e
        yield comp, version
        yield from walk_components(comp.get('components'), None if isinstance(version, SbomError) else version)

def parse_c_int(value):
    return int(re.sub(r'[uUlL]+$', '', value), 0)

def resolve_version(comp, parent_version=None):
    """Return the component version, reading it from source when `version_from` is set."""
    if 'version' in comp:
        return with_parent(str(comp['version']), parent_version)
    rule = comp.get('version_from') or comp.get('version_check')
    if not rule:
        raise SbomError(f'{comp["name"]}: neither "version" nor "version_from" is set')
    file_path = os.path.join(REPO_ROOT, rule['file'])
    if not os.path.isfile(file_path):
        raise SbomError(f'{comp["name"]}: version file not found: {rule["file"]}')
    with open(file_path, encoding='utf-8', errors='replace') as f:
        content = f.read()
    parts = []
    for pattern in rule['patterns']:
        match = re.search(pattern, content)
        if not match:
            raise SbomError(f'{comp["name"]}: pattern {pattern!r} not found in {rule["file"]}')
        value = match.group(1)
        parts.append(str(parse_c_int(value)) if rule.get('int') else value)
    return rule.get('join', '.').join(parts)

def with_parent(text, parent_version):
    """Substitute "{parent_version}" (version of the enclosing component)."""
    if text and '{parent_version}' in text:
        if parent_version is None:
            raise SbomError(f'"{{parent_version}}" used outside a nested component: {text}')
        return text.replace('{parent_version}', parent_version)
    return text

def is_excluded(rel_path, excludes):
    return any(fnmatch.fnmatch(rel_path, pattern) for pattern in excludes)

def list_files(rel_path, excludes=()):
    """Sorted repo-relative files of a file or directory."""
    abs_path = os.path.join(REPO_ROOT, rel_path)
    if os.path.isfile(abs_path):
        files = [rel_path]
    else:
        files = []
        for root, dirs, names in os.walk(abs_path):
            dirs[:] = [d for d in dirs if not d.startswith('.git')]
            for name in names:
                file_rel = os.path.relpath(os.path.join(root, name), REPO_ROOT).replace(os.sep, '/')
                if not name.startswith('.git') and not is_excluded(file_rel, excludes):
                    files.append(file_rel)
    return sorted(files)

def hash_path(rel_path, excludes=()):
    """SHA-256 over the sorted (relative path, file SHA-256) list of a file or directory."""
    files = list_files(rel_path, excludes)
    digest = hashlib.sha256()
    for file_rel in files:
        with open(os.path.join(REPO_ROOT, file_rel), 'rb') as f:
            digest.update(f'{file_rel}\0{hashlib.sha256(f.read()).hexdigest()}\n'.encode())
    return digest.hexdigest(), len(files)

def hash_file(path):
    digest = hashlib.sha256()
    with open(path, 'rb') as f:
        for chunk in iter(lambda: f.read(1 << 20), b''):
            digest.update(chunk)
    return digest.hexdigest()

def license_refs_in(expression):
    return set(re.findall(r'LicenseRef-[A-Za-z0-9.-]+', expression))

def fmt(template, version):
    return template.replace('{version}', version) if template else None

def cpe_for(comp, version):
    """CPE with "{version}" substituted; `cpe_version` maps the version to NVD's spelling:
    the groups of its pattern, put together with `join`."""
    rule = comp.get('cpe_version')
    if rule:
        match = re.search(rule['pattern'], version)
        if not match:
            raise SbomError(f'{comp["name"]}: cpe_version pattern {rule["pattern"]!r} does not match version {version!r}')
        version = rule.get('join', '').join(match.groups())
        version = version.lower() if rule.get('lower') else version
    return fmt(comp.get('cpe'), version)

## ---------------------------------------------------------------------------
## Model
## ---------------------------------------------------------------------------

def build_model(config, sdk_version, archives):
    """Resolve the YAML into a tree of plain dicts used by both output formats."""
    release_url = f'{config["sdk"]["vcs"]}/releases/download/mikroSDK-{sdk_version}'
    used_archives = set()

    def node(comp, ref, version, parent_version=None, parent_libraries=()):
        archive = comp.get('archive')
        entry = {
            'ref': ref,
            'name': comp['name'],
            'version': version,
            'supplier': comp['supplier'],
            'license': comp['license'],
            'copyright': comp.get('copyright'),
            'purl': fmt(comp.get('purl'), version),
            'cpe': cpe_for(comp, version),
            'website': comp.get('website'),
            'vcs': comp.get('vcs'),
            'path': comp.get('path'),
            'modified': with_parent(comp.get('modified'), parent_version),
            'libraries': comp.get('libraries') or list(parent_libraries),
            'source_files': [],
            'archive': None,
            'children': [],
        }
        if archive and archive in archives:
            used_archives.add(archive)
            entry['archive'] = {
                'name': archive,
                'sha256': hash_file(archives[archive]),
                'url': f'{release_url}/{archive}',
            }
        if entry['path']:
            entry['content_sha256'], entry['file_count'] = hash_path(entry['path'], comp.get('exclude', []))
            if entry['libraries'] and (parent_version or comp.get('shared_library')):
                ## Object files are named after the source file, without its directory
                entry['source_files'] = sorted({os.path.basename(f) for f in list_files(entry['path'], comp.get('exclude', []))
                                                if f.endswith(SOURCE_SUFFIXES)})
        for child in comp.get('components') or []:
            entry['children'].append(node(child, f'{ref}/{slug(child["name"])}',
                                          resolve_version(child, version), version, entry['libraries']))
        return entry

    sdk = dict(config['sdk'])
    sdk.setdefault('archive', 'mikrosdk.7z')
    root = node(sdk, 'mikrosdk', sdk_version)
    root['children'] = [node(c, slug(c['name']), resolve_version(c)) for c in config['components']]

    unknown = set(archives) - used_archives
    if unknown:
        raise SbomError(f'archives not mapped to any component (set "archive:" in the YAML): {sorted(unknown)}')
    return root

def iter_nodes(node):
    yield node
    for child in node['children']:
        yield from iter_nodes(child)

## ---------------------------------------------------------------------------
## CycloneDX 1.6
## ---------------------------------------------------------------------------

def cdx_component(node, root=False):
    comp = {
        'type': 'library',
        'bom-ref': node['ref'],
        'supplier': {k: ([v] if k == 'url' else v) for k, v in node['supplier'].items()},
        'name': node['name'],
        'version': node['version'],
        'licenses': [{'expression': node['license']}],
    }
    if node['copyright']:
        comp['copyright'] = node['copyright']
    if node['modified']:
        comp['pedigree'] = {'notes': node['modified']}
    if node['purl']:
        comp['purl'] = node['purl']
    if node['cpe']:
        comp['cpe'] = node['cpe']
    refs = []
    if node['website']:
        refs.append({'type': 'website', 'url': node['website']})
    if node['vcs']:
        refs.append({'type': 'vcs', 'url': node['vcs']})
    if node['archive']:
        comp['hashes'] = [{'alg': 'SHA-256', 'content': node['archive']['sha256']}]
        refs.append({'type': 'distribution', 'url': node['archive']['url'],
                     'hashes': [{'alg': 'SHA-256', 'content': node['archive']['sha256']}]})
    if refs:
        comp['externalReferences'] = refs
    if node['path'] and not root:
        comp['properties'] = [
            {'name': 'mikrosdk:source-path', 'value': node['path']},
            {'name': 'mikrosdk:content-sha256', 'value': node['content_sha256']},
            {'name': 'mikrosdk:file-count', 'value': str(node['file_count'])},
        ]
        comp['properties'] += [{'name': 'mikrosdk:library', 'value': name} for name in node['libraries']]
        comp['properties'] += [{'name': 'mikrosdk:source-file', 'value': name} for name in node['source_files']]
    if node['children'] and not root:
        comp['components'] = [cdx_component(child) for child in node['children']]
    return comp

def to_cyclonedx(root, timestamp):
    deps = []
    for node in iter_nodes(root):
        deps.append({'ref': node['ref'], 'dependsOn': [c['ref'] for c in node['children']]})
    return {
        '$schema': 'http://cyclonedx.org/schema/bom-1.6.schema.json',
        'bomFormat': 'CycloneDX',
        'specVersion': '1.6',
        'serialNumber': f'urn:uuid:{uuid.uuid4()}',
        'version': 1,
        'metadata': {
            'timestamp': timestamp,
            'lifecycles': [{'phase': 'build'}],
            'tools': {'components': [{'type': 'application', 'name': TOOL_NAME, 'version': TOOL_VERSION}]},
            'component': cdx_component(root, root=True),
            'manufacturer': {'name': root['supplier']['name'], 'url': [root['supplier']['url']]},
            'supplier': {'name': root['supplier']['name'], 'url': [root['supplier']['url']]},
        },
        'components': [cdx_component(child) for child in root['children']],
        'dependencies': deps,
    }

## ---------------------------------------------------------------------------
## SPDX 2.3
## ---------------------------------------------------------------------------

def spdx_id(node):
    return 'SPDXRef-Package-' + re.sub(r'[^A-Za-z0-9.-]+', '-', node['ref'])

def spdx_package(node):
    pkg = {
        'name': node['name'],
        'SPDXID': spdx_id(node),
        'versionInfo': node['version'],
        'supplier': f'Organization: {node["supplier"]["name"]}',
        'downloadLocation': (node['archive'] or {}).get('url') or node['vcs'] or node['website'] or 'NOASSERTION',
        'filesAnalyzed': False,
        'licenseConcluded': node['license'],
        'licenseDeclared': node['license'],
        'copyrightText': node['copyright'] or 'NOASSERTION',
        'primaryPackagePurpose': 'LIBRARY',
    }
    if node['website']:
        pkg['homepage'] = node['website']
    if node['archive']:
        pkg['packageFileName'] = node['archive']['name']
        pkg['checksums'] = [{'algorithm': 'SHA256', 'checksumValue': node['archive']['sha256']}]
    if node['path']:
        pkg['comment'] = (f'Vendored in mikroSDK at "{node["path"]}"; content SHA-256 over sorted '
                          f'(path, file SHA-256) list: {node["content_sha256"]} ({node["file_count"]} files).')
    if node['modified']:
        pkg['comment'] = f'{pkg.get("comment", "")} Modified: {node["modified"]}'.strip()
    refs = []
    if node['purl']:
        refs.append({'referenceCategory': 'PACKAGE-MANAGER', 'referenceType': 'purl', 'referenceLocator': node['purl']})
    if node['cpe']:
        refs.append({'referenceCategory': 'SECURITY', 'referenceType': 'cpe23Type', 'referenceLocator': node['cpe']})
    if refs:
        pkg['externalRefs'] = refs
    return pkg

def to_spdx(root, config, timestamp):
    packages, relationships = [], [
        {'spdxElementId': 'SPDXRef-DOCUMENT', 'relationshipType': 'DESCRIBES', 'relatedSpdxElement': spdx_id(root)}
    ]
    used_refs = set()
    for node in iter_nodes(root):
        packages.append(spdx_package(node))
        used_refs |= license_refs_in(node['license'])
        for child in node['children']:
            relationships.append({'spdxElementId': spdx_id(node), 'relationshipType': 'CONTAINS',
                                  'relatedSpdxElement': spdx_id(child)})
    extracted = []
    for ref in sorted(used_refs):
        info = config['license_refs'][ref]
        entry = {'licenseId': ref, 'name': info['name'], 'extractedText': info['text']}
        if info.get('url'):
            entry['seeAlsos'] = [info['url']]
        extracted.append(entry)
    name = f'mikroSDK-{root["version"]}'
    doc = {
        'spdxVersion': 'SPDX-2.3',
        'dataLicense': 'CC0-1.0',
        'SPDXID': 'SPDXRef-DOCUMENT',
        'name': name,
        'documentNamespace': f'{config["sdk"]["vcs"]}/sbom/{name}-{uuid.uuid4()}',
        'creationInfo': {
            'created': timestamp,
            'creators': [f'Organization: {root["supplier"]["name"]}', f'Tool: {TOOL_NAME}-{TOOL_VERSION}'],
        },
        'documentDescribes': [spdx_id(root)],
        'packages': packages,
        'relationships': relationships,
    }
    if extracted:
        doc['hasExtractedLicensingInfos'] = extracted
    return doc

## ---------------------------------------------------------------------------
## Validation
## ---------------------------------------------------------------------------

def validate_outputs(cdx_path, spdx_path):
    try:
        from cyclonedx.schema import SchemaVersion
        from cyclonedx.validation.json import JsonStrictValidator
        from spdx_tools.spdx.parser.parse_anything import parse_file
        from spdx_tools.spdx.validation.document_validator import validate_full_spdx_document
    except ImportError as e:
        raise SbomError(f'--validate needs the packages from scripts/sbom/requirements.txt ({e})')

    with open(cdx_path, encoding='utf-8') as f:
        error = JsonStrictValidator(SchemaVersion.V1_6).validate_str(f.read())
    if error:
        raise SbomError(f'CycloneDX validation failed: {error}')

    messages = validate_full_spdx_document(parse_file(spdx_path))
    if messages:
        raise SbomError('SPDX validation failed:\n' + '\n'.join(f'  - {m.validation_message}' for m in messages))
    print('Validation passed (CycloneDX 1.6 schema, SPDX 2.3 spec).')

## ---------------------------------------------------------------------------
## Drift check
## ---------------------------------------------------------------------------

def library_targets():
    """Names of the CMake library targets defined in the repository."""
    result = subprocess.run(['git', 'ls-files', '--cached', '--others', '--exclude-standard', '--', '*CMakeLists.txt'],
                            cwd=REPO_ROOT, capture_output=True, text=True, check=True)
    names = set()
    for rel_path in result.stdout.splitlines():
        abs_path = os.path.join(REPO_ROOT, rel_path)
        if os.path.isfile(abs_path):
            with open(abs_path, encoding='utf-8', errors='replace') as f:
                names.update(LIBRARY_PATTERN.findall(f.read()))
    return names

def check_inventory(config):
    """Return a list of problems where the YAML no longer matches the repository."""
    problems = []
    sdk = config['sdk']
    try:
        sdk_version = resolve_version({**sdk, 'version_from': sdk['version_check']})
    except SbomError as e:
        sdk_version = e
    covered = []
    targets = library_targets()

    ## Versions resolve and paths exist; LicenseRefs are declared
    for comp, version in [(sdk, sdk_version)] + list(walk_components(config['components'])):
        if isinstance(version, SbomError):
            problems.append(str(version))
        else:
            print(f'  {comp["name"]}: {version}')
            try:
                cpe_for(comp, version)
            except SbomError as e:
                problems.append(str(e))
        for path in ([comp['path']] if comp.get('path') else []) + comp.get('extra_paths', []):
            if not os.path.exists(os.path.join(REPO_ROOT, path)):
                problems.append(f'{comp["name"]}: path does not exist: {path}')
            covered.append(path)
        for library in comp.get('libraries', []):
            if library not in targets:
                problems.append(f'{comp["name"]}: no CMakeLists.txt defines the library "{library}"')
        for ref in license_refs_in(comp['license']):
            if ref not in config.get('license_refs', {}):
                problems.append(f'{comp["name"]}: {ref} is not defined in license_refs')

    ## Every directory directly under a third-party root is accounted for
    first_party = config.get('first_party', [])
    roots = config.get('thirdparty_roots', [])
    for root in roots:
        for name in sorted(os.listdir(os.path.join(REPO_ROOT, root))):
            rel = f'{root}/{name}'
            if not os.path.isdir(os.path.join(REPO_ROOT, rel)):
                continue
            ## Covered when it is (inside) a path listed below this root, or it only groups
            ## listed paths. A parent component (e.g. LVGL) does not cover its bundled libs.
            inside = any(k == rel or (rel.startswith(k + '/') and k.startswith(root + '/'))
                         for k in covered + first_party)
            groups = any(k.startswith(rel + '/') for k in covered + first_party + roots)
            if not (inside or groups):
                problems.append(f'unlisted third-party directory: {rel} '
                                f'(add it to sbom/components.yaml, or to first_party if it is MikroE/glue code)')

    ## No foreign copyright notice outside listed component paths
    ## thirdparty/ itself is covered by the directory check above; sbom/ and
    ## scripts/sbom/ quote third-party copyrights on purpose
    excludes = [f':(exclude){p}' for p in covered + ['thirdparty', 'sbom', 'scripts/sbom']]
    result = subprocess.run(['git', 'grep', '--untracked', '-nIiE', NOTICE_PATTERN, '--', '.'] + excludes,
                            cwd=REPO_ROOT, capture_output=True, text=True)
    if result.returncode not in (0, 1):
        problems.append(f'git grep failed: {result.stderr.strip()}')
    for line in result.stdout.splitlines():
        if not FIRST_PARTY_PATTERN.search(line):
            problems.append(f'third-party notice outside any listed component: {line.strip()}')
    return problems

## ---------------------------------------------------------------------------

def main():
    parser = argparse.ArgumentParser(description='Generate the mikroSDK SBOM (CycloneDX + SPDX).')
    parser.add_argument('--config', default=DEFAULT_CONFIG, help='Component inventory YAML')
    parser.add_argument('--version', help='SDK version, e.g. 2.21.0 (default: read from mikrosdk_version.h)')
    parser.add_argument('--out-dir', default='sbom_out', help='Output directory')
    parser.add_argument('--archive', action='append', default=[],
                        help='Release archive to hash; mapped to a component by file name (repeatable)')
    parser.add_argument('--validate', action='store_true', help='Validate outputs against the specifications')
    parser.add_argument('--check', action='store_true', help='Only verify the inventory against the repository')
    parser.add_argument('--root', help='SDK sources to describe, e.g. an extracted mikrosdk.7z (default: this repository)')
    args = parser.parse_args()

    if args.root:
        if args.check:
            parser.error('--check verifies this repository and cannot be combined with --root')
        global REPO_ROOT
        REPO_ROOT = os.path.abspath(args.root)

    with open(args.config, encoding='utf-8') as f:
        config = yaml.safe_load(f)

    try:
        if args.check:
            print('Checking SBOM inventory...')
            problems = check_inventory(config)
            if problems:
                print('\nSBOM inventory is out of date:')
                for problem in problems:
                    print(f'  - {problem}')
                sys.exit(1)
            print('SBOM inventory is up to date.')
            return

        source_version = resolve_version({**config['sdk'], 'version_from': config['sdk']['version_check']})
        version = (args.version or source_version).removeprefix('mikroSDK-')
        if version != source_version:
            print(f'WARNING: version {version} differs from mikrosdk_version.h ({source_version})')

        archives = {}
        for path in args.archive:
            if not os.path.isfile(path):
                raise SbomError(f'archive not found: {path}')
            archives[os.path.basename(path)] = path

        epoch = os.environ.get('SOURCE_DATE_EPOCH')
        moment = datetime.fromtimestamp(int(epoch), timezone.utc) if epoch else datetime.now(timezone.utc)
        timestamp = moment.strftime('%Y-%m-%dT%H:%M:%SZ')

        root = build_model(config, version, archives)
        os.makedirs(args.out_dir, exist_ok=True)
        cdx_path = os.path.join(args.out_dir, f'SBOM_mikroSDK_v{version}.cdx.json')
        spdx_path = os.path.join(args.out_dir, f'SBOM_mikroSDK_v{version}.spdx.json')
        with open(cdx_path, 'w', encoding='utf-8') as f:
            json.dump(to_cyclonedx(root, timestamp), f, indent=2, ensure_ascii=False)
        with open(spdx_path, 'w', encoding='utf-8') as f:
            json.dump(to_spdx(root, config, timestamp), f, indent=2, ensure_ascii=False)

        print(f'SBOM for mikroSDK {version}:')
        for node in list(iter_nodes(root))[1:]:
            print(f'  {node["ref"]:<60} {node["version"]:<35} {node["license"]}')
        print(f'Written: {cdx_path}\nWritten: {spdx_path}')

        if args.validate:
            validate_outputs(cdx_path, spdx_path)
    except SbomError as e:
        print(f'ERROR: {e}')
        sys.exit(1)

if __name__ == '__main__':
    main()
