from elasticsearch import Elasticsearch

# Index item name -> package type whose entries it lists
SUPPORTED_ITEMS = {
    'necto_supported_devices': 'mcu',
    'necto_supported_boards': 'board'
}

def _fetch_all_documents(es : Elasticsearch, index_name):
    # Make sure that everything indexed earlier in this run is searchable
    es.indices.refresh(index=index_name)

    query_search = {
        "size": 5000,
        "query": {
            "match_all": {}
        }
    }

    response = None
    num_of_retries = 1
    while num_of_retries <= 10:
        try:
            response = es.search(index=index_name, body=query_search)
            if not response['timed_out']:
                break
        except Exception:
            print("Executing search query - retry number %i" % num_of_retries)
        num_of_retries += 1

    if not response:
        raise ValueError(f"Failed to fetch documents from {index_name}!")

    documents = []
    for eachHit in response['hits']['hits']:
        if not 'name' in eachHit['_source']:
            continue
        if '_doc' == eachHit.get('_type'):
            documents.append(eachHit['_source'])

    return documents

def _collect_items(documents, requested_type, include_hidden):
    all_items = []
    for document in documents:
        if requested_type != document.get('type'):
            continue
        if not include_hidden and document.get('hidden', False):
            continue
        if 'mcus' in document:
            for mcu in document['mcus']:
                all_items.append(mcu.upper())
        else:
            all_items.append(document['display_name'])

    # Remove duplicates
    return sorted(set(all_items))

def update_necto_supported_items(es : Elasticsearch, index_name, include_hidden):
    '''
    Overwrites necto_supported_devices and necto_supported_boards items with everything
    currently indexed. With include_hidden=False (Live index) only items with hidden=false
    are listed, otherwise (Test/Experimental) the hidden flag is disregarded.
    Prints out items that were added or removed.
    '''
    documents = _fetch_all_documents(es, index_name)

    print(f"\n## Supported items in NECTO ({'all indexed items' if include_hidden else 'only items with hidden=false'}):")

    for item_name, item_type in SUPPORTED_ITEMS.items():
        current_item = next((doc for doc in documents if item_name == doc['name']), None)
        if not current_item:
            print(f'- WARNING: **{item_name}** is not indexed in this index, skipping it.')
            continue

        previous_items = set(current_item.get('items', []))
        all_supported_items = _collect_items(documents, item_type, include_hidden)

        added_items = sorted(set(all_supported_items) - previous_items)
        removed_items = sorted(previous_items - set(all_supported_items))

        if not added_items and not removed_items:
            print(f'- No changes for **{item_name}** ({len(all_supported_items)} items).')
            continue

        current_item['items'] = all_supported_items
        # Kibana v8 requires _type to be in body in order to have doc_type defined
        current_item['_type'] = '_doc'
        response = es.index(index=index_name, doc_type=None, id=item_name, body=current_item)
        if not response['result'] in ['updated', 'created']:
            raise ValueError(f"Failed to update {item_name}!")

        print(f'\n### Updated **{item_name}** ({len(previous_items)} -> {len(all_supported_items)} items)')
        if added_items:
            print('#### Added:')
            print('- ' + '\n- '.join(added_items))
        if removed_items:
            print('#### Removed:')
            print('- ' + '\n- '.join(removed_items))
