'''
Board and card packages are uploaded to one GitHub release per MCU vendor
(e.g. all boards/cards with Nuvoton MCUs go to the "Nuvoton Board and Card packages" release),
because a single release can hold at most 1000 assets.

Vendor releases are not versioned: a package asset is replaced in its vendor release only when
its content hash changes. metadata.json (uploaded to the general "mikroSDK-X.Y.Z" release) records,
for every package, the vendor and the tag of the release that holds its asset ("release_tag").
'''

import os, re, time, json, requests
from typing import Any, Dict, List, Optional

API = 'https://api.github.com'

# Packages whose boards carry MCUs of several vendors (Fusion, UNI-DS, Mikromedia 7, ...)
# or whose vendor could not be resolved are uploaded to this release.
MULTI_VENDOR = 'MIKROE'

# Database vendor names that share a release with another vendor
VENDOR_ALIASES = {
    'Atmel': 'Microchip'
}

def normalize_vendor(vendor: str) -> str:
    return VENDOR_ALIASES.get(vendor, vendor)

def vendor_slug(vendor: str) -> str:
    return re.sub(r'[^a-z0-9]+', '-', vendor.lower()).strip('-')

def vendor_release_tag(vendor: str) -> str:
    ''' e.g. "Nuvoton" -> "packages-nuvoton", "Texas Instruments" -> "packages-texas-instruments" '''
    return f'packages-{vendor_slug(vendor)}'

def vendor_release_name(vendor: str) -> str:
    return f'{vendor} Board and Card packages'

def is_vendor_release_tag(tag: str) -> bool:
    return str(tag or '').startswith('packages-')


class VendorReleases:
    ''' Creates vendor releases on demand and uploads/replaces package assets in them. '''

    def __init__(self, repo: str, token: str, *, timeout_s: int = 120, max_retries: int = 5, retry_backoff_s: float = 1.5):
        self.repo = repo
        self.timeout_s = timeout_s
        self.max_retries = max_retries
        self.retry_backoff_s = retry_backoff_s

        self.session = requests.Session()
        self.session.headers.update({
            'Authorization': f'token {token}',
            'Accept': 'application/vnd.github+json',
            'User-Agent': 'mikrosdk-vendor-release-uploader/1.0'
        })

        self._releases: Dict[str, Dict[str, Any]] = {}       # tag -> release
        self._assets: Dict[int, List[Dict[str, Any]]] = {}    # release id -> assets

    # ---------------------------
    # Releases
    # ---------------------------
    def release_for_vendor(self, vendor: str) -> Dict[str, Any]:
        ''' The vendor release, created if it does not exist yet. '''
        tag = vendor_release_tag(vendor)
        if tag in self._releases:
            return self._releases[tag]

        response = self.session.get(f'{API}/repos/{self.repo}/releases/tags/{tag}', timeout=self.timeout_s)
        if response.status_code == 404:
            response = self._request('POST', f'{API}/repos/{self.repo}/releases', json={
                'tag_name': tag,
                'name': vendor_release_name(vendor),
                'body': f'Board and card packages for {vendor} MCUs. '
                        'Assets are replaced only when the package content changes; '
                        'see metadata.json of the mikroSDK release for the package list.',
                'draft': False,
                'prerelease': False,
                'generate_release_notes': False,
                # Never let a vendor release become the "latest" one - that is always a mikroSDK release
                'make_latest': 'false'
            })
            print(f'\033[34mCreated release: {vendor_release_name(vendor)} ({tag})\033[0m')
            self._assets[response.json()['id']] = []
        else:
            response.raise_for_status()

        self._releases[tag] = response.json()
        return self._releases[tag]

    def assets(self, release: Dict[str, Any]) -> List[Dict[str, Any]]:
        release_id = release['id']
        if release_id not in self._assets:
            self._assets[release_id] = get_all_release_assets(self.repo, release_id, self.session)
        return self._assets[release_id]

    def find_asset(self, release: Dict[str, Any], asset_name: str) -> Optional[Dict[str, Any]]:
        return next((asset for asset in self.assets(release) if asset['name'] == asset_name), None)

    # ---------------------------
    # Assets
    # ---------------------------
    def upload(self, release: Dict[str, Any], file_path: str) -> Dict[str, Any]:
        ''' Uploads file_path to release, replacing an asset of the same name. '''
        asset_name = os.path.basename(file_path)
        existing = self.find_asset(release, asset_name)
        if existing:
            self._request('DELETE', f'{API}/repos/{self.repo}/releases/assets/{existing["id"]}')
            self.assets(release).remove(existing)
            print(f'\033[91mAsset deleted: {asset_name} ({release["tag_name"]})\033[0m')

        upload_url = str(release['upload_url']).split('{')[0]
        with open(file_path, 'rb') as file:
            response = self._request(
                'POST', upload_url,
                params={'name': asset_name},
                headers={'Content-Type': 'application/x-7z-compressed'},
                data=file
            )
        asset = response.json()
        self.assets(release).append(asset)
        print(f'\033[92mUploaded asset: {asset_name} to release {release["tag_name"]}\033[0m')
        return asset

    # ---------------------------
    # Request wrapper with retries
    # ---------------------------
    def _request(self, method: str, url: str, **kwargs) -> requests.Response:
        last_exc: Optional[Exception] = None
        for attempt in range(1, self.max_retries + 1):
            try:
                # Rewind the upload stream on retries
                if hasattr(kwargs.get('data'), 'seek'):
                    kwargs['data'].seek(0)
                response = self.session.request(method, url, timeout=self.timeout_s, **kwargs)
                if response.status_code in (500, 502, 503, 504, 429):
                    raise requests.HTTPError(f'Transient error {response.status_code}', response=response)
                if response.status_code == 403 and response.headers.get('Retry-After'):
                    time.sleep(float(response.headers['Retry-After']))
                    continue
                response.raise_for_status()
                return response
            except (requests.Timeout, requests.ConnectionError, requests.HTTPError) as e:
                last_exc = e
                if attempt < self.max_retries:
                    time.sleep(self.retry_backoff_s * (attempt ** 1.2))
                    continue
                break
        assert last_exc is not None
        raise last_exc


# ---------------------------
# Readers (used by indexing / checks)
# ---------------------------
def get_all_release_assets(repo: str, release_id: int, session_or_headers) -> List[Dict[str, Any]]:
    ''' All assets of a release (paginated). Accepts a requests.Session or a headers dict. '''
    get = session_or_headers.get if isinstance(session_or_headers, requests.Session) else \
          (lambda url, **kw: requests.get(url, headers=session_or_headers, **kw))
    assets, page = [], 1
    while True:
        response = get(f'{API}/repos/{repo}/releases/{release_id}/assets', params={'per_page': 100, 'page': page}, timeout=60)
        response.raise_for_status()
        batch = response.json()
        assets.extend(batch)
        if len(batch) < 100:
            return assets
        page += 1

def package_release_tags(metadata: Dict[str, Any]) -> Dict[str, str]:
    ''' package_name -> release_tag for every package in metadata.json that lives in a vendor release '''
    tags = {}
    for package in (metadata or {}).get('packages', {}).values():
        if package.get('release_tag'):
            tags[package['package_name']] = package['release_tag']
    return tags

def collect_package_assets(repo: str, api_headers: Dict[str, str], main_release_assets: List[Dict[str, Any]], metadata: Dict[str, Any]) -> List[Dict[str, Any]]:
    '''
    Assets of the general release plus the vendor release assets metadata.json points to.
    A package listed with a release_tag is taken from that release only (an asset of the same
    name in the general release is an older, pre-vendor-release upload and is ignored).
    Metadata without release_tag (older releases) resolves to the general release assets as before.
    '''
    package_tags = package_release_tags(metadata)
    assets = [asset for asset in main_release_assets if os.path.splitext(asset['name'])[0] not in package_tags]

    for tag in sorted(set(package_tags.values())):
        response = requests.get(f'{API}/repos/{repo}/releases/tags/{tag}', headers=api_headers, timeout=60)
        if response.status_code == 404:
            print(f'\033[91mRelease {tag} referenced by metadata.json does not exist!\033[0m')
            continue
        response.raise_for_status()
        wanted = {name for name, package_tag in package_tags.items() if package_tag == tag}
        for asset in get_all_release_assets(repo, response.json()['id'], api_headers):
            if os.path.splitext(asset['name'])[0] in wanted:
                assets.append(asset)

    return assets

def fetch_release_metadata(release: Dict[str, Any], token: str) -> Optional[Dict[str, Any]]:
    ''' metadata.json of a release, or None '''
    asset = next((item for item in release.get('assets', []) if item['name'] == 'metadata.json'), None)
    if not asset:
        return None
    response = requests.get(asset['url'], headers={'Authorization': f'Bearer {token}', 'Accept': 'application/octet-stream'}, timeout=120)
    response.raise_for_status()
    return json.loads(response.content)
