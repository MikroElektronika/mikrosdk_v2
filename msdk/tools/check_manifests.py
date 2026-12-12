#!/usr/bin/env python3
"""Validate every mikroSDK manifest in msdk/manifest/ and every group in
msdk/manifest/groups/.

Checks the rules of msdk/manifest/schema.json and groups/schema.json (without
needing the jsonschema package), and also what a schema cannot express:

  - the target name is <architecture sdk_dir>_<vendor sdk_dir> from
    msdk/contract/contract.json, and equals the file name;
  - every include folder and source file exists (with exact letter case,
    so the list also works on case-sensitive file systems);
  - every source carries the source guard (msdk/tools/apply_source_guards.py)
    and includes msdk_config.h before it;
  - every group a manifest offers exists, and adds no file or folder the
    manifest or another of its groups already has;
  - a group's module is in the contract, and no other module turns it on (the
    build would not know that it has to add the group);
  - only third-party sources of a group have no guard, and no manifest offers
    two groups for the same module.

Usage:
    python msdk/tools/check_manifests.py            # all manifests and groups
    python msdk/tools/check_manifests.py FILE...    # only these manifests, and all groups
Exit code 1 if any problem is found.
"""

import json
import pathlib
import re
import sys

SDK_ROOT = pathlib.Path(__file__).resolve().parents[2]
MANIFEST_DIR = SDK_ROOT / 'msdk' / 'manifest'
GROUP_DIR = MANIFEST_DIR / 'groups'
CONTRACT = SDK_ROOT / 'msdk' / 'contract' / 'contract.json'

GUARD_MARK = '/* MSDK_SOURCE_GUARD */'
KEYS = {'manifest_version', 'target', 'description', 'include_dirs', 'sources'}
OPTIONAL_KEYS = {'groups'}
GROUP_KEYS = {'manifest_version', 'group', 'module', 'description', 'third_party', 'include_dirs', 'sources'}
FIRST_DIRS = ['msdk/include', 'msdk/compat']
SEGMENT = re.compile(r'^[^/\\:]+$')


def valid_relpath(p):
    if p == '.':
        return True
    parts = p.split('/')
    return all(SEGMENT.match(s) and s not in ('.', '..') for s in parts)


def exists_exact_case(rel):
    """True if rel exists under SDK_ROOT with exactly this letter case."""
    if rel == '.':
        return True
    cur = SDK_ROOT
    for part in rel.split('/'):
        try:
            names = {c.name for c in cur.iterdir()}
        except (NotADirectoryError, FileNotFoundError):
            return False
        if part not in names:
            return False
        cur = cur / part
    return True


def valid_targets():
    c = json.loads(CONTRACT.read_text(encoding='utf-8'))
    arch_dir = {a['id']: a['sdk_dir'] for a in c['architectures']}
    return {f"{arch_dir[v['arch']]}_{v['sdk_dir']}" for v in c['vendors']}


def check_source(rel):
    text = (SDK_ROOT / rel).read_text(encoding='utf-8', errors='replace')
    problems = []
    cfg = text.find('#include "msdk_config.h"')
    mark = text.find(GUARD_MARK)
    if cfg < 0:
        problems.append('does not include "msdk_config.h"')
    if mark < 0:
        problems.append('has no source guard (run msdk/tools/apply_source_guards.py)')
    elif cfg > mark:
        problems.append('includes "msdk_config.h" after the source guard')
    elif text.count(GUARD_MARK) != 2:
        problems.append(f'needs exactly two {GUARD_MARK} markers (#if and #endif)')
    return problems


def display_name(path):
    return path.relative_to(SDK_ROOT).as_posix() if path.is_relative_to(SDK_ROOT) else str(path)


def load_object(path, keys, optional, err):
    """The file's JSON object, or None. Reports what manifests and groups share."""
    try:
        m = json.loads(path.read_text(encoding='utf-8'))
    except json.JSONDecodeError as e:
        err(f'invalid JSON: {e}')
        return None
    if not isinstance(m, dict):
        err('top level must be an object')
        return None
    for k in sorted(keys - m.keys()):
        err(f'missing key "{k}"')
    for k in sorted(m.keys() - keys - optional):
        err(f'unknown key "{k}"')
    if m.get('manifest_version') != 1:
        err('manifest_version must be 1')
    if not isinstance(m.get('description'), str) or not m.get('description'):
        err('description must be a non-empty string')
    return m


def check_paths(m, key, err, may_be_empty=False):
    """Check the list of paths m[key]; a broken list is replaced by an empty one."""
    items = m.get(key)
    if not isinstance(items, list) or not all(isinstance(x, str) for x in items) or not (items or may_be_empty):
        err(f'{key} must be a {"" if may_be_empty else "non-empty "}list of strings')
        m[key] = []
        return
    seen = set()
    for x in items:
        if x in seen:
            err(f'{key}: duplicate "{x}"')
        seen.add(x)
        if not valid_relpath(x):
            err(f'{key}: "{x}" must be relative, with forward slashes and no ".."')
        elif not exists_exact_case(x):
            err(f'{key}: "{x}" does not exist (letter case must match)')
        elif key != 'sources' and not (SDK_ROOT / x).is_dir():
            err(f'{key}: "{x}" is not a folder')


def check_sources(sources, err, third_party=()):
    folders = tuple(d + '/' for d in third_party)
    for src in sources:
        if not src.endswith('.c'):
            err(f'sources: "{src}" is not a .c file')
        elif valid_relpath(src) and exists_exact_case(src):
            if folders and src.startswith(folders):
                if GUARD_MARK in (SDK_ROOT / src).read_text(encoding='utf-8', errors='replace'):
                    err(f'{src}: third-party source has a source guard; it must stay unmodified')
                continue
            for p in check_source(src):
                err(f'{src}: {p}')


def check_group(path, modules):
    """(problems, the group or None)"""
    errors = []

    def err(msg):
        errors.append(f'{display_name(path)}: {msg}')

    g = load_object(path, GROUP_KEYS, set(), err)
    if g is None:
        return errors, None
    if g.get('group') != path.stem:
        err(f'group "{g.get("group")}" does not match the file name "{path.stem}"')
    module = g.get('module')
    if module not in modules:
        err(f'module "{module}" is not in the contract')
    for m in modules.values():
        if module in m.get('requires', []) or module in [r['module'] for r in m.get('requires_if', [])]:
            err(f'module {m["id"]} turns {module} on, but the build adds this group only for {module} itself')
    check_paths(g, 'third_party', err, may_be_empty=True)
    check_paths(g, 'include_dirs', err, may_be_empty=True)
    check_paths(g, 'sources', err)
    check_sources(g['sources'], err, g['third_party'])
    for d in g['third_party']:
        if not any(x == d or x.startswith(d + '/') for x in g['sources'] + g['include_dirs']):
            err(f'third_party: "{d}" holds no source or include folder of the group')
    return errors, g


def check_manifest(path, targets, groups):
    errors = []

    def err(msg):
        errors.append(f'{display_name(path)}: {msg}')

    m = load_object(path, KEYS, OPTIONAL_KEYS, err)
    if m is None:
        return errors

    target = m.get('target')
    if target != path.stem:
        err(f'target "{target}" does not match the file name "{path.stem}"')
    if target not in targets:
        err(f'target "{target}" is not <arch>_<vendor> from the contract '
            f'(valid: {", ".join(sorted(targets))})')
    for key in ('include_dirs', 'sources'):
        check_paths(m, key, err)

    dirs = m['include_dirs']
    if dirs[:2] != FIRST_DIRS:
        err('include_dirs must start with ' + ', '.join(f'"{d}"' for d in FIRST_DIRS))
    if '.' not in dirs:
        err('include_dirs must contain "." (the SDK root, for profile and board headers)')

    check_sources(m['sources'], err)

    names = m.get('groups', [])
    if not isinstance(names, list) or not all(isinstance(x, str) for x in names):
        err('groups must be a list of strings')
        names = []
    owner = {(key, x): 'the manifest' for key in ('include_dirs', 'sources') for x in m[key]}
    by_module = {}
    for name in names:
        if names.count(name) > 1:
            err(f'groups: duplicate "{name}"')
        if name not in groups:
            err(f'groups: msdk/manifest/groups/{name}.json does not exist')
            continue
        g = groups[name]
        if g is None:
            continue  # its own problems are reported by check_group
        other = by_module.setdefault(g.get('module'), name)
        if other != name:
            err(f'groups: "{other}" and "{name}" are both for module {g.get("module")}')
        for key in ('include_dirs', 'sources'):
            for x in g[key]:
                first = owner.setdefault((key, x), f'group "{name}"')
                if first != f'group "{name}"':
                    err(f'groups: "{name}" adds "{x}", which {first} already has')
    return errors


def schema_errors(path):
    """Validate against the schema.json next to it too, when the jsonschema package is installed
    (CI installs it, so the schema and this script cannot drift apart)."""
    try:
        import jsonschema
    except ImportError:
        return []
    schema = json.loads((path.parent / 'schema.json' if path.parent == GROUP_DIR
                         else MANIFEST_DIR / 'schema.json').read_text(encoding='utf-8'))
    try:
        doc = json.loads(path.read_text(encoding='utf-8'))
    except json.JSONDecodeError:
        return []  # reported by check_manifest
    validator = jsonschema.Draft202012Validator(schema)
    return [f'{path.name}: schema: {"/".join(map(str, e.absolute_path)) or "(top)"}: {e.message}'
            for e in validator.iter_errors(doc)]


def main(argv):
    targets = valid_targets()
    modules = {m['id']: m for m in json.loads(CONTRACT.read_text(encoding='utf-8'))['modules']}
    paths = [pathlib.Path(a).resolve() for a in argv] if argv else \
        sorted(p for p in MANIFEST_DIR.glob('*.json') if p.name != 'schema.json')
    if not paths:
        print('no manifests found')
        return 1
    errors = []
    groups = {}
    for p in sorted(p for p in GROUP_DIR.glob('*.json') if p.name != 'schema.json'):
        problems, groups[p.stem] = check_group(p, modules)
        errors += problems + schema_errors(p)
    offered = set()
    for p in paths:
        errors += check_manifest(p, targets, groups)
        try:
            offered |= set(json.loads(p.read_text(encoding='utf-8')).get('groups', []))
        except (json.JSONDecodeError, AttributeError, TypeError):
            pass  # reported by check_manifest
        errors += schema_errors(p)
    if not argv:
        errors += [f'msdk/manifest/groups/{g}.json: no manifest offers this group' for g in sorted(groups.keys() - offered)]
    for e in errors:
        print(e)
    print(f'{len(paths)} manifest(s) and {len(groups)} group(s) checked, {len(errors)} problem(s)')
    return 1 if errors else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
