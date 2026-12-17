import argparse, requests

import support as support
import classes.release_per_vendor as vendor_releases

def get_headers(api, token):
    if api:
        return {
            'Authorization': f'token {token}'
        }
    else:
        return {
            'Authorization': f'Bearer {token}',
            'Accept': 'application/octet-stream'
        }

def fetch_existing_asset_names(release):
    return [asset['name'] for asset in release['assets']]

def fetch_package_names(release, token):
    '''
    Asset names of the release plus the board/card packages listed in its metadata.json:
    those are uploaded to per-vendor releases, not to the mikroSDK release itself.
    '''
    names = {asset.replace('.7z', '') for asset in fetch_existing_asset_names(release)}
    metadata = vendor_releases.fetch_release_metadata(release, token)
    if metadata:
        names.update(package['package_name'] for package in metadata.get('packages', {}).values())
    return sorted(names)

def main(token, repo, current_tag, previous_tag):
    found_dif = False

    print('\033[96mFetching the current tag release info...\033[0m')
    if current_tag != "latest":
        current_release = support.get_specified_release(repo, get_headers(True, token), current_tag)
    else:
        current_release = support.get_latest_release(repo, get_headers(True, token))

    print('\033[96mFetching the previous tag release info...\033[0m')
    if previous_tag != "latest":
        previous_release = support.get_specified_release(repo, get_headers(True, token), previous_tag)
    else:
        previous_release = support.get_latest_release(repo, get_headers(True, token))

    current_assets = fetch_package_names(current_release, token)
    previous_assets = fetch_package_names(previous_release, token)

    for current_asset in current_assets:
        if current_asset not in previous_assets:
            print(f"\033[93m{current_release['tag_name']} release has {current_asset} which is not present in {previous_release['tag_name']}!")
            # Write the line to a file
            with open("result_compare.txt", "a") as file:
                file.write(f'{current_release['tag_name']} release has {current_asset} which is not present in {previous_release['tag_name']}!\n')
            found_dif = True

    for previous_asset in previous_assets:
        if previous_asset not in current_assets:
            print(f"\033[93m{previous_release['tag_name']} release has {previous_asset} which is not present in {current_release['tag_name']}!")
            # Write the line to a file
            with open("result_compare.txt", "a") as file:
                file.write(f'{previous_release['tag_name']} release has {previous_asset} which is not present in {current_release['tag_name']}!\n')
            found_dif = True

    if found_dif == False:
        print(f"\033[92mThere is no difference in asset names between {current_release['tag_name']} and {previous_release['tag_name']} releases!")

    return


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description="Compare release assets for 2 releases.")
    parser.add_argument("token", help="GitHub Token")
    parser.add_argument("repo", help="Repository name, e.g., 'username/repo'")
    parser.add_argument("--current_tag", help="Tag name for the current release", default="latest")
    parser.add_argument("--previous_tag", help="Tag name for the previous release", default="mikroSDK-2.13.0")
    args = parser.parse_args()
    print("Starting the comparation process...")
    main(args.token, args.repo, args.current_tag, args.previous_tag)
    print("Comparation process completed.")
