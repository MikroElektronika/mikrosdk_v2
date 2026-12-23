'''
Synchronizes indexed packages with the release spreadsheet and the release metadata:
    - published_at and hidden come from the release spreadsheet
    - download links and hashes come from metadata.json and the release assets it points to
    - board/card packages from metadata.json that are missing in the index are added

Only reports the differences unless --apply is set.
Packages missing from the spreadsheet keep their published_at and hidden values.
'''

import os, re, sys, copy, argparse, requests
from datetime import datetime
from zoneinfo import ZoneInfo

import support
import classes.class_es as es
import classes.release_per_vendor as vendor_releases
import classes.release_spreadsheet as spreadsheet
import classes.necto_supported_items as necto_supported_items

ReleaseState = spreadsheet.ReleaseState

def newest_release(repo, api_headers):
    ''' Highest mikroSDK-X.Y.Z release, pre-releases included '''
    response = requests.get(
        f'https://api.github.com/repos/{repo}/git/matching-refs/tags/mikroSDK-', headers=api_headers, timeout=60
    )
    response.raise_for_status()
    versions = []
    for ref in response.json():
        match = re.fullmatch(r'refs/tags/mikroSDK-(\d+)\.(\d+)\.(\d+)', ref['ref'])
        if match:
            versions.append(tuple(map(int, match.groups())))
    for version in sorted(versions, reverse=True):
        try:
            return support.get_specified_release(repo, api_headers, 'mikroSDK-%d.%d.%d' % version)
        except requests.HTTPError as e:
            # Tag without a published release
            if e.response.status_code != 404:
                raise
    raise ValueError('No mikroSDK release found!')

def fetch_release(repo, api_headers, release_version, live):
    if 'auto' != release_version:
        return support.get_specified_release(repo, api_headers, release_version)
    # Test/Experimental are indexed from pre-releases, before they are promoted to latest
    return support.get_latest_release(repo, api_headers) if live else newest_release(repo, api_headers)

def increment_version(version):
    major, minor, patch = map(int, version.split('.'))
    return f'{major}.{minor}.{patch + 1}'

def published_at(release_date):
    return f'{release_date.isoformat()}T06:00:00Z'

def new_document(package, asset, state, live):
    ''' Same fields as set by index.py '''
    return {
        'name': package['package_name'],
        'display_name': package['display_name'],
        'author': 'MIKROE',
        'hidden': live and ReleaseState.UPCOMING == state.state,
        'icon': re.sub(r'(general_files/)(.*?)(/resources)', r'\1master\3', package['icon']),
        'type': package['type'],
        'version': '1.0.0',
        'created_at': asset['created_at'],
        'updated_at': asset['updated_at'],
        'published_at': published_at(state.date),
        'category': package['category'],
        'download_link': asset['browser_download_url'],
        'download_link_api': asset['url'],
        'install_location': package['install_location'],
        'package_changed': True,
        'show_package_info': True,
        'hash': package['hash'],
        'gh_package_name': asset['name']
    }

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
            updated['version'] = increment_version(document['version'])
            updated['updated_at'] = asset['updated_at']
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

def plan(indexed_items, packages, assets, releases, today, live, pattern):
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
        # mikroSDK is dated by its own release flow
        if 'display_name' not in document or 'mikrosdk' == document['name'] or not pattern.search(document['name']):
            continue
        package, asset = packages.get(document['name']), assets.get(document['name'])
        if package and not asset:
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
        if name in indexed_names or not pattern.search(name):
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

    hidden = [new['display_name'] for _, old, new in updates if new.get('hidden') and not old.get('hidden')]
    if hidden:
        lines += ['', '### Visible packages that become hidden', ''] + [f'- {name}' for name in hidden]
    if updates:
        lines += ['', '### Updates', '', '| Package | Field | Old | New |', '| --- | --- | --- | --- |']
        for _, old, new in updates:
            for field in ('published_at', 'hidden', 'version', 'hash', 'download_link', 'download_link_api'):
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
    parser.add_argument('repo', help="Repository name, e.g., 'username/repo'")
    parser.add_argument('--index_type', type=str.lower, choices=['live', 'test'], required=True)
    parser.add_argument('--release_version', default='auto',
                        help='Release to take links and hashes from. "auto" is the latest release for Live and the newest one (pre-releases included) for Test.')
    parser.add_argument('--regex', default='.+', help='Only synchronize packages whose name matches')
    parser.add_argument('--apply', action='store_true', help='Write the changes to the index')
    args = parser.parse_args()

    live = 'live' == args.index_type
    pattern = re.compile(args.regex)
    token = os.environ['GH_TOKEN']
    api_headers = {'Authorization': f'token {token}'}

    releases = spreadsheet.fetch(os.environ['RELEASES_SPREADSHEET'])

    release = fetch_release(args.repo, api_headers, args.release_version, live)
    print(f'Using links and hashes from {release["tag_name"]}.')
    metadata = vendor_releases.fetch_release_metadata(release, token)
    if not metadata:
        raise ValueError(f'metadata.json is missing in {release["tag_name"]}!')
    packages = {package['package_name']: package for package in metadata['packages'].values()}
    assets = {
        os.path.splitext(asset['name'])[0]: asset
        for asset in vendor_releases.collect_package_assets(args.repo, api_headers, release['assets'], metadata)
        if asset['name'].endswith('.7z')
    }

    es_instance = es.index(
        es_host=os.environ['ES_HOST'], es_user=os.environ['ES_USER'], es_password=os.environ['ES_PASSWORD'],
        index=os.environ['ES_INDEX'], token=token
    )
    es_instance.fetch(query_size=10000)
    if not es_instance.indexed_items:
        raise ValueError('Index is empty!')

    today = datetime.now(ZoneInfo('Europe/Belgrade')).date()
    updates, creates, warnings = plan(es_instance.indexed_items, packages, assets, releases, today, live, pattern)

    # Report first, so there is a trace of the old values even if writing fails
    text = report(updates, creates, warnings, args.apply)
    print(text)
    if 'GITHUB_STEP_SUMMARY' in os.environ:
        with open(os.environ['GITHUB_STEP_SUMMARY'], 'a') as summary:
            # Step summary is limited to 1 MiB
            summary.write(text if len(text.encode()) < 1000000 else 'Report is too long, see the job log.\n')

    if not args.apply:
        return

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
