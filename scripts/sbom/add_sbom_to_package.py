"""
Add an SBOM to an already released mikrosdk.7z.

The SBOM is generated from the files inside the package, so its hashes match what
was shipped (release-time edits such as the `code` -> `_code` rename included).

Usage:
    # Only generate the SBOM files (e.g. to upload them as release assets)
    python scripts/sbom/add_sbom_to_package.py --archive mikrosdk.7z --out-dir sbom_out

    # Also pack them into mikrosdk.7z (sbom/ folder), replacing the archive in place
    python scripts/sbom/add_sbom_to_package.py --archive mikrosdk.7z --out-dir sbom_out --repack
"""

import os, sys, glob, shutil, argparse, tempfile, subprocess

import py7zr

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.abspath(os.path.join(SCRIPT_DIR, '..', '..'))
## Layout created by create_7z_archive in scripts/package.py
PACKAGE_SRC = os.path.join('mikroSDK_v2', 'src')
## Shipped next to the generated SBOM files, as in a regular release
SBOM_DOCS = ('README.md', 'components.yaml')

def pack(source_dir, archive_path):
    """Pack every file of source_dir, keeping paths relative to it (files only, like package.py)."""
    with py7zr.SevenZipFile(archive_path, 'w') as archive:
        for root, dirs, files in os.walk(source_dir):
            dirs.sort()
            for name in sorted(files):
                file_path = os.path.join(root, name)
                archive.write(file_path, os.path.relpath(file_path, source_dir))

def main():
    parser = argparse.ArgumentParser(description='Add an SBOM to an already released mikrosdk.7z.')
    parser.add_argument('--archive', required=True, help='Released mikrosdk.7z')
    parser.add_argument('--out-dir', default='sbom_out', help='Where to write the SBOM files')
    parser.add_argument('--version', help='SDK version (default: read from the package)')
    parser.add_argument('--repack', action='store_true', help='Pack the SBOM into the archive, replacing it in place')
    args = parser.parse_args()

    archive_path = os.path.abspath(args.archive)
    out_dir = os.path.abspath(args.out_dir)
    work_dir = tempfile.mkdtemp(prefix='mikrosdk_sbom_')
    try:
        print(f'Extracting {archive_path}...')
        with py7zr.SevenZipFile(archive_path, 'r') as archive:
            archive.extractall(work_dir)
        src_dir = os.path.join(work_dir, PACKAGE_SRC)
        if not os.path.isdir(src_dir):
            sys.exit(f'ERROR: {PACKAGE_SRC} not found in {archive_path}')

        ## Generate into a fresh folder so only this run's files are copied/packed
        gen_dir = os.path.join(work_dir, 'generated')
        command = [sys.executable, '-u', os.path.join(SCRIPT_DIR, 'generate_sbom.py'),
                   '--root', src_dir, '--out-dir', gen_dir, '--validate']
        if args.version:
            command += ['--version', args.version.removeprefix('mikroSDK-')]
        subprocess.run(command, check=True)
        sbom_files = sorted(glob.glob(os.path.join(gen_dir, 'SBOM_mikroSDK_*.json')))
        os.makedirs(out_dir, exist_ok=True)
        for sbom_file in sbom_files:
            shutil.copy2(sbom_file, out_dir)

        if args.repack:
            sbom_dir = os.path.join(src_dir, 'sbom')
            os.makedirs(sbom_dir, exist_ok=True)
            ## Drop SBOM files of another version, if the package already had any (mikrosdk-*: up to 2.21.2)
            for pattern in ('SBOM_mikroSDK_*.json', 'mikrosdk-*.json'):
                for old in glob.glob(os.path.join(sbom_dir, pattern)):
                    os.remove(old)
            for name in SBOM_DOCS:
                shutil.copy2(os.path.join(REPO_ROOT, 'sbom', name), sbom_dir)
            for sbom_file in sbom_files:
                shutil.copy2(sbom_file, sbom_dir)
            shutil.rmtree(gen_dir)

            print(f'Repacking {archive_path}...')
            new_archive = archive_path + '.new'
            pack(work_dir, new_archive)
            os.replace(new_archive, archive_path)
            print(f'Packed SBOM into {archive_path} ({PACKAGE_SRC}/sbom)')
    finally:
        shutil.rmtree(work_dir, ignore_errors=True)

if __name__ == '__main__':
    main()
