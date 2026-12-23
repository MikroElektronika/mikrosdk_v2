'''
Synchronizes indexed board, card and MCU packages with the release spreadsheet and the release metadata:
    - published_at and hidden come from the release spreadsheet
    - download links and hashes come from metadata.json of the latest release and the assets it points to
      (mikrosdk_v2 for boards and cards, core_packages for MCUs)
    - packages from metadata.json that are missing in the index are added

Only reports the differences unless --apply is set.
Packages missing from the spreadsheet keep their published_at and hidden values.
'''

import os, re, sys, copy, argparse
from datetime import datetime
from zoneinfo import ZoneInfo

import support
import add_extra_index_info as extra_info
import classes.class_es as es
import classes.release_per_vendor as vendor_releases
import classes.release_spreadsheet as spreadsheet
import classes.necto_supported_items as necto_supported_items

ReleaseState = spreadsheet.ReleaseState

PACKAGE_TYPES = ('board', 'card', 'mcu')

def fetch_packages(repo, api_headers, token):
    '''
    Packages listed in metadata.json of the latest release and the assets they are stored in.
    :return: (package name -> metadata.json entry, package name -> GitHub asset)
    '''
    release = support.get_latest_release(repo, api_headers)
    metadata = vendor_releases.fetch_release_metadata(release, token)
    if not metadata:
        raise ValueError(f'metadata.json is missing in {repo} {release["tag_name"]}!')
    print(f'Using links and hashes from {repo} {release["tag_name"]}.')

    # core_packages has a plain list where "name" is the package name
    entries = [{**item, 'package_name': item['name']} for item in metadata] \
        if isinstance(metadata, list) else metadata['packages'].values()
    packages = {}
    for entry in entries:
        # Several boards can share one package (frame/bezel), index.py uses the first one
        packages.setdefault(entry['package_name'], entry)

    assets = {
        os.path.splitext(asset['name'])[0]: asset
        for asset in vendor_releases.collect_package_assets(repo, api_headers, release['assets'], {'packages': packages})
        if asset['name'].endswith('.7z')
    }
    return packages, assets

def version_key(version):
    return tuple(map(int, version.lstrip('v').split('.')))

def next_version(version, package):
    ''' Increased patch version, or the version from metadata.json (MCU packages) if it is higher '''
    major, minor, patch = version_key(version)
    return max(f'{major}.{minor}.{patch + 1}', package.get('version') or '0.0.0', key=version_key)

def published_at(release_date):
    return f'{release_date.isoformat()}T06:00:00Z'

def new_document(package, asset, state, live):
    ''' Same fields as set by index.py '''
    document = {
        'name': package['package_name'],
        'display_name': package['display_name'],
        'author': 'MIKROE',
        'hidden': live and ReleaseState.UPCOMING == state.state,
        'type': package['type'],
        'version': package.get('version') or '1.0.0',
        'created_at': asset['created_at'],
        'updated_at': asset['updated_at'],
        'published_at': published_at(state.date),
        'category': package['category'],
        'download_link': asset['browser_download_url'],
        'download_link_api': asset['url'],
        'install_location': package['install_location'],
        'package_changed': True,
        'hash': package['hash'],
        'gh_package_name': asset['name']
    }
    if 'mcu' == package['type']:
        document.update({
            'compilers': package['compilers'],
            'dependencies': ['preinit', 'unit_test_lib', 'mikroe_utils_common'],
            'mcus': package['mcus']
        })
    else:
        document.update({
            'icon': re.sub(r'(general_files/)(.*?)(/resources)', r'\1master\3', package['icon']),
            'show_package_info': True
        })
    return document

def update_document(document, package, asset, state, live):
    ''' Returns updated copy of the indexed document '''
    updated = copy.deepcopy(document)

    if package and asset:
        updated['download_link'] = asset['browser_download_url']
        updated['download_link_api'] = asset['url']
        if package['hash'] != document.get('hash'):
            # Version must follow the hash: index.py increases it only when hashes differ,
            # so updating the hash alone would hide the package update from NECTO.
            updated['hash'] = package['hash']
            updated['version'] = next_version(document['version'], package)
            updated['updated_at'] = asset['updated_at']
            for field in ('mcus', 'compilers'):
                if package.get(field):
                    updated[field] = package[field]
            updated['package_changed'] = True

    if state and ReleaseState.UNCONFIRMED != state.state:
        # Keep the exact time if the date is already correct
        if str(document.get('published_at', ''))[:10] != state.date.isoformat():
            updated['published_at'] = published_at(state.date)
        # Hidden packages are only a Live index concept
        if live:
            updated['hidden'] = ReleaseState.UPCOMING == state.state
            if document.get('hidden') and not updated['hidden']:
                updated['package_changed'] = True
                if 'show_package_info' in updated:
                    updated['show_package_info'] = True

    return updated

def plan(indexed_items, packages, assets, releases, today, live):
    '''
    Compares the index with the spreadsheet and metadata without changing anything.
    :param indexed_items: items as fetched by class_es
    :param packages: package name -> metadata.json entry
    :param assets: package name -> GitHub asset
    :param releases: normalized display name -> spreadsheet rows
    :return: (documents to update, documents to create, warnings)
    '''
    updates, creates, warnings = [], [], []

    def release_state(display_name):
        rows = releases.get(spreadsheet.normalize(display_name))
        state = spreadsheet.resolve(rows, today) if rows else None
        if state and ReleaseState.UNCONFIRMED == state.state:
            warnings.append(f'{display_name}: release date {state.date} has passed, but its status is not "Released"')
        return state

    for item in indexed_items:
        document = item['source']
        if document.get('type') not in PACKAGE_TYPES:
            continue
        package, asset = packages.get(document['name']), assets.get(document['name'])
        if not package:
            warnings.append(f'{document["display_name"]}: not in the latest metadata.json, link and hash not checked')
        elif not asset:
            warnings.append(f'{document["display_name"]}: no release asset found, link and hash not checked')
        state = release_state(document['display_name'])
        try:
            updated = update_document(document, package, asset, state, live)
        except (KeyError, ValueError, AttributeError) as e:
            warnings.append(f'{document["display_name"]}: skipped, unexpected index content ({e!r})')
            continue
        if updated != document:
            updates.append((item['doc']['id'], document, updated))

    indexed_names = {item['source']['name'] for item in indexed_items}
    for name, package in sorted(packages.items()):
        if name in indexed_names:
            continue
        state = release_state(package['display_name'])
        if name not in assets:
            warnings.append(f'{package["display_name"]}: not indexed, no release asset found')
        elif not state:
            warnings.append(f'{package["display_name"]}: not indexed, no release date in the spreadsheet')
        elif ReleaseState.UNCONFIRMED != state.state:
            creates.append((name, new_document(package, assets[name], state, live)))

    # Upcoming names that match nothing are most likely misspelled or not packaged yet
    known = {spreadsheet.normalize(item['source'].get('display_name', '')) for item in indexed_items}
    known |= {spreadsheet.normalize(package['display_name']) for package in packages.values()}
    for key, rows in releases.items():
        if key not in known and max(row.date for row in rows) >= today:
            warnings.append(f'{rows[0].name}: in the spreadsheet, but there is no package with that display name')

    return updates, creates, warnings

def report(updates, creates, warnings, applied):
    ''' Markdown report '''
    def cell(value):
        return str(value).replace('|', '\\|')

    lines = [f'## Index synchronization ({"applied" if applied else "report only, nothing changed"})', '']
    lines.append(f'{len(updates)} to update, {len(creates)} to add, {len(warnings)} warnings')

    for title, value in (('Visible packages that become hidden', True), ('Hidden packages that become visible', False)):
        names = [f'- {new["display_name"]} ({new["published_at"][:10]})' for _, old, new in updates
                 if bool(old.get('hidden')) != value and bool(new.get('hidden')) == value]
        if names:
            lines += ['', f'### {title} ({len(names)})', ''] + names
    if updates:
        lines += ['', '### Updates', '', '| Package | Field | Old | New |', '| --- | --- | --- | --- |']
        for _, old, new in updates:
            for field in ('published_at', 'hidden', 'version', 'hash', 'download_link', 'download_link_api'):
                # API link is listed only if it is the only link that changed
                if 'download_link_api' == field and old.get('download_link') != new.get('download_link'):
                    continue
                if old.get(field) != new.get(field):
                    lines.append(f'| {cell(new["display_name"])} | {field} | {cell(old.get(field))} | {cell(new.get(field))} |')
    if creates:
        lines += ['', '### Added', '', '| Package | published_at | hidden |', '| --- | --- | --- |']
        lines += [f'| {cell(doc["display_name"])} | {doc["published_at"]} | {doc["hidden"]} |' for _, doc in creates]
    if warnings:
        lines += ['', '### Warnings', ''] + [f'- {warning}' for warning in warnings]
    return '\n'.join(lines) + '\n'

def main():
    parser = argparse.ArgumentParser(description='Synchronize the index with release spreadsheet and metadata.')
    parser.add_argument('--index_type', type=str.lower, choices=['live', 'test'], required=True)
    parser.add_argument('--apply', action='store_true', help='Write the changes to the index')
    args = parser.parse_args()

    live = 'live' == args.index_type
    token = os.environ['GH_TOKEN']
    api_headers = {'Authorization': f'token {token}'}

    releases = spreadsheet.fetch(os.environ['RELEASES_SPREADSHEET'])

    packages, assets = {}, {}
    for repo in ('MikroElektronika/mikrosdk_v2', 'MikroElektronika/core_packages'):
        repo_packages, repo_assets = fetch_packages(repo, api_headers, token)
        packages.update(repo_packages)
        assets.update({name: asset for name, asset in repo_assets.items() if name in repo_packages})

    es_instance = es.index(
        es_host=os.environ['ES_HOST'], es_user=os.environ['ES_USER'], es_password=os.environ['ES_PASSWORD'],
        index=os.environ['ES_INDEX'], token=token
    )
    es_instance.fetch(query_size=10000)
    if not es_instance.indexed_items:
        raise ValueError('Index is empty!')

    today = datetime.now(ZoneInfo('Europe/Belgrade')).date()
    updates, creates, warnings = plan(es_instance.indexed_items, packages, assets, releases, today, live)

    # Report first, so there is a trace of the old values even if writing fails
    text = report(updates, creates, warnings, args.apply)
    print(text)
    if 'GITHUB_STEP_SUMMARY' in os.environ:
        with open(os.environ['GITHUB_STEP_SUMMARY'], 'a') as summary:
            # Step summary is limited to 1 MiB
            summary.write(text if len(text.encode()) < 1000000 else 'Report is too long, see the job log.\n')

    if not args.apply:
        return

    for _, document in creates:
        if document['type'] in ('board', 'card'):
            try:
                extra_info.add(document, token, es_instance.index)
            except Exception as e:
                print(f'{support.Colors.WARNING}No extra information for {document["display_name"]}: {e}{support.Colors.ENDC}')

    failed = []
    for write, doc_id, document in \
            [(es_instance.update, doc_id, new) for doc_id, _, new in updates] + \
            [(es_instance.create, doc_id, new) for doc_id, new in creates]:
        try:
            write(None, doc_id, document)
        except Exception as e:
            print(f'{support.Colors.FAIL}Failed to index {document["display_name"]}: {e}{support.Colors.ENDC}')
            failed.append(document['display_name'])

    # Visible packages may have changed, refresh the supported devices and boards lists
    necto_supported_items.update_necto_supported_items(
        es_instance.es_instance, es_instance.index, include_hidden=not live
    )
    if failed:
        sys.exit(f'{len(failed)} packages failed to index: {", ".join(failed)}')

if __name__ == '__main__':
    main()
