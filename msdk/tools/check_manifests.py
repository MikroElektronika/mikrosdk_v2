#!/usr/bin/env python3
"""Validate every mikroSDK manifest in msdk/manifest/.

Checks the rules of msdk/manifest/schema.json (without needing the
jsonschema package), and also what a schema cannot express:

  - the target name is <architecture sdk_dir>_<vendor sdk_dir> from
    msdk/contract/contract.json, and equals the file name;
  - every include folder and source file exists (with exact letter case,
    so the list also works on case-sensitive file systems);
  - every source carries the source guard (msdk/tools/apply_source_guards.py)
    and includes msdk_config.h before it.

Usage:
    python msdk/tools/check_manifests.py            # all manifests
    python msdk/tools/check_manifests.py FILE...    # only these
Exit code 1 if any problem is found.
"""

import json
import pathlib
import re
import sys

SDK_ROOT = pathlib.Path(__file__).resolve().parents[2]
MANIFEST_DIR = SDK_ROOT / 'msdk' / 'manifest'
CONTRACT = SDK_ROOT / 'msdk' / 'contract' / 'contract.json'

GUARD_MARK = '/* MSDK_SOURCE_GUARD */'
KEYS = {'manifest_version', 'target', 'description', 'include_dirs', 'sources'}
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


def check_manifest(path, targets):
    errors = []

    name = path.relative_to(SDK_ROOT).as_posix() if path.is_relative_to(SDK_ROOT) else str(path)

    def err(msg):
        errors.append(f'{name}: {msg}')

    try:
        m = json.loads(path.read_text(encoding='utf-8'))
    except json.JSONDecodeError as e:
        err(f'invalid JSON: {e}')
        return errors
    if not isinstance(m, dict):
        err('top level must be an object')
        return errors

    for k in sorted(KEYS - m.keys()):
        err(f'missing key "{k}"')
    for k in sorted(m.keys() - KEYS):
        err(f'unknown key "{k}"')
    if m.get('manifest_version') != 1:
        err('manifest_version must be 1')

    target = m.get('target')
    if target != path.stem:
        err(f'target "{target}" does not match the file name "{path.stem}"')
    if target not in targets:
        err(f'target "{target}" is not <arch>_<vendor> from the contract '
            f'(valid: {", ".join(sorted(targets))})')
    if not isinstance(m.get('description'), str) or not m.get('description'):
        err('description must be a non-empty string')

    for key in ('include_dirs', 'sources'):
        items = m.get(key)
        if not isinstance(items, list) or not items or not all(isinstance(x, str) for x in items):
            err(f'{key} must be a non-empty list of strings')
            m[key] = []
            continue
        seen = set()
        for x in items:
            if x in seen:
                err(f'{key}: duplicate "{x}"')
            seen.add(x)
            if not valid_relpath(x):
                err(f'{key}: "{x}" must be relative, with forward slashes and no ".."')
            elif not exists_exact_case(x):
                err(f'{key}: "{x}" does not exist (letter case must match)')
            elif key == 'include_dirs' and not (SDK_ROOT / x).is_dir():
                err(f'{key}: "{x}" is not a folder')

    dirs = m['include_dirs']
    if dirs[:2] != FIRST_DIRS:
        err('include_dirs must start with ' + ', '.join(f'"{d}"' for d in FIRST_DIRS))
    if '.' not in dirs:
        err('include_dirs must contain "." (the SDK root, for profile and board headers)')

    for src in m['sources']:
        if not src.endswith('.c'):
            err(f'sources: "{src}" is not a .c file')
        elif valid_relpath(src) and exists_exact_case(src):
            for p in check_source(src):
                err(f'{src}: {p}')
    return errors


def schema_errors(path):
    """Validate against schema.json too, when the jsonschema package is installed
    (CI installs it, so the schema and this script cannot drift apart)."""
    try:
        import jsonschema
    except ImportError:
        return []
    schema = json.loads((MANIFEST_DIR / 'schema.json').read_text(encoding='utf-8'))
    try:
        doc = json.loads(path.read_text(encoding='utf-8'))
    except json.JSONDecodeError:
        return []  # reported by check_manifest
    validator = jsonschema.Draft202012Validator(schema)
    return [f'{path.name}: schema: {"/".join(map(str, e.absolute_path)) or "(top)"}: {e.message}'
            for e in validator.iter_errors(doc)]


def main(argv):
    targets = valid_targets()
    paths = [pathlib.Path(a).resolve() for a in argv] if argv else \
        sorted(p for p in MANIFEST_DIR.glob('*.json') if p.name != 'schema.json')
    if not paths:
        print('no manifests found')
        return 1
    errors = []
    for p in paths:
        errors += check_manifest(p, targets)
        errors += schema_errors(p)
    for e in errors:
        print(e)
    print(f'{len(paths)} manifest(s) checked, {len(errors)} problem(s)')
    return 1 if errors else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
