"""Follow the dispatch ledger's directions on Talclock's collision map."""
import json
from pathlib import Path
import re
import struct
import unittest

ROOT = Path(__file__).resolve().parents[2]


class DispatchClueTest(unittest.TestCase):
    def test_route_reaches_charm_from_the_mart(self):
        town = json.loads((ROOT / 'data/maps/Talclock/map.json').read_text())
        layouts = json.loads((ROOT / 'data/layouts/layouts.json').read_text())
        layout = next(it for it in layouts['layouts'] if it['id'] == town['layout'])
        tiles = (ROOT / layout['blockdata_filepath']).read_bytes()
        door = next(it for it in town['warp_events'] if it['dest_map'] == 'MAP_TALCLOCK_MART')
        charm = next(it for it in town['bg_events'] if it.get('item') == 'ITEM_MYSTIC_WATER')
        ledger = (ROOT / 'data/maps/TalclockSpecial0/scripts.inc').read_text()
        prop = ledger.split('Night_Property:\n', 1)[1].split('Night_PropertyFound:', 1)[0]
        self.assertIn('goto_if_set ' + charm['flag'] + ', Night_PropertyFound', prop)
        label = re.search(r'msgbox (\w+),', prop)[1]
        text = re.search(rf'^{label}:\s+\.string "([^"]+)"', ledger, re.M)[1]
        text = text.replace('\\n', ' ').replace('\\p', ' ').lower()
        self.assertIn('start just outside the mart door', text)
        self.assertIn('search in front of your boots', text)
        steps = re.findall(r'\b(one|two|three|four|five|six|seven|eight|nine) (?:steps? )?(east|south|west|north)\b', text)
        self.assertTrue(steps, 'No directions found in the actual game text')
        x, y = door['x'], door['y'] + 1
        occupied = {(it['x'], it['y']) for it in town['object_events']}
        numbers = 'one two three four five six seven eight nine'.split()
        for count, heading in steps:
            dx, dy = {'east': (1, 0), 'south': (0, 1), 'west': (-1, 0), 'north': (0, -1)}[heading]
            for _ in range(numbers.index(count) + 1):
                x, y = x + dx, y + dy
                self.assertTrue(0 <= x < layout['width'] and 0 <= y < layout['height'])
                tile = struct.unpack_from('<H', tiles, 2 * (layout['width'] * y + x))[0]
                self.assertFalse(tile & 0xc00, f'Clue walks into a wall at {(x,y)}')
                self.assertNotIn((x, y), occupied)
        self.assertFalse(charm['underfoot'])
        self.assertEqual((x + dx, y + dy), (charm['x'], charm['y']))


if __name__ == '__main__':
    unittest.main()
