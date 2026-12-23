'''
Reads release dates from the release spreadsheet (same table the release calendar uses).
Columns: 0 - product name, 2 - status ("Released" or anything else), 3 - release date (dd.mm.yyyy),
6 - product type. Status is "Released" for upcoming packages too, so the date is what counts.
'''

import csv, io, re, requests
from dataclasses import dataclass
from datetime import date, datetime
from typing import Dict, List, Optional

CLOCK_PREFIX = 'clock for '
# Product types that are relevant for board, card and MCU packages
PRODUCT_TYPES = ('board', 'card', 'mcu', 'clock')

@dataclass(frozen=True)
class Row:
    name: str           # as written in the spreadsheet
    date: date
    released: bool      # status column says "Released"
    clock_only: bool    # "Clock for X" - an update of an already existing package

@dataclass(frozen=True)
class ReleaseState:
    RELEASED = 'released'       # visible, published on `date`
    UPCOMING = 'upcoming'       # hidden until `date`
    UNCONFIRMED = 'unconfirmed' # date has passed, but status is not "Released"
    state: str
    date: date

def normalize(name: str) -> str:
    # Commas are not used consistently ("K66, K65 and K26" / "K66, K65, and K26")
    return re.sub(r'[\s,]+', ' ', name).strip().casefold()

def parse(text: str) -> Dict[str, List[Row]]:
    ''' normalized display name -> spreadsheet rows. Rows without a valid date are ignored. '''
    rows = {}
    # csv module is required - some display names contain commas
    for columns in csv.reader(io.StringIO(text)):
        if len(columns) < 7 or columns[6].strip().lower() not in PRODUCT_TYPES or not columns[0].strip():
            continue
        try:
            release_date = datetime.strptime(columns[3].strip(), '%d.%m.%Y').date()
        except ValueError:
            continue

        key = normalize(columns[0])
        clock_only = key.startswith(CLOCK_PREFIX)
        rows.setdefault(key.removeprefix(CLOCK_PREFIX), []).append(
            Row(columns[0].strip(), release_date, 'Released' == columns[2].strip(), clock_only)
        )
    return rows

def fetch(spreadsheet_id: str) -> Dict[str, List[Row]]:
    response = requests.get(
        f'https://docs.google.com/spreadsheets/d/{spreadsheet_id}/export?format=csv', timeout=60
    )
    response.raise_for_status()
    rows = parse(response.content.decode('utf-8'))
    if not rows:
        raise ValueError('No releases found in the spreadsheet - check its link, access rights and columns!')
    return rows

def resolve(rows: List[Row], today: date) -> Optional[ReleaseState]:
    '''
    Newest release that is already out wins, so a planned update never hides a released package.
    Returns None if the rows say nothing about the package itself (only a planned clock update).
    '''
    released = [row.date for row in rows if row.released and row.date <= today]
    if released:
        return ReleaseState(ReleaseState.RELEASED, max(released))

    package_rows = [row for row in rows if not row.clock_only]
    if not package_rows:
        return None
    past = [row.date for row in package_rows if row.date <= today]
    if past:
        return ReleaseState(ReleaseState.UNCONFIRMED, max(past))
    return ReleaseState(ReleaseState.UPCOMING, min(row.date for row in package_rows))
