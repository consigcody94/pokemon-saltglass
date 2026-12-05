"""Authored dock, trail and town placements. Never change pickup flags or object order."""
import re
import textwrap
from field_supplies import SUPPLIES

# Grounded speakers keep their existing script and local ID; boats stay afloat.
DRY_POSTS = {'SiltbarrowTown_EventScript_Keeper_paradox': (21, 14), 'Talclock_EventScript_Ferry': (21, 29), 'Sedgelanding_EventScript_Keeper_beasts': (20, 15), 'SurveyQuest5_EventScript_Clerk': (23, 15), 'OsterraSeaWest_EventScript_ember': (46, 16)}

TOWN_NOTES = {'SiltbarrowTown': 'Station kit: for bites on the ballast. The porter keeps the spare dose under a sleeper.|Start just outside the station. Walk three steps east. Search the next tile ahead.', 'GalenabarrowTown': "Miner's tally: rope at the seam mouth. A spare Great Ball fell off the last shop order.|Start just outside the Mart. Walk three steps east. Search the next tile ahead.", 'CobaltreachTown': "Hall lost property: an Ether rolled out of the examiner's bag. Nobody saw a thing. Everybody signed the slip.|Start just outside the hall. Walk three steps west. Search the next tile ahead.", 'Sedgelanding': 'Seed exchange: a gardener left one Miracle Seed for the next pair of muddy boots.|Start just outside the Mart. Walk three steps east. Search the next tile ahead.', 'Marlmills': 'Ward night book: keep one Max Ether in reserve. The day shift keeps moving the key.|Start just outside the Center. Walk three steps east. Search the next tile ahead.', 'Sedgefell': 'Cold stores: the ice that will not melt stays OUTSIDE the Center. We learned that one.|Start just outside the Center. Walk three steps south. Search the next tile ahead.', 'Loamcut': "Metalworkers' chalk mark: one sample coat for a trainer who knows where to look.|Start just outside the Gym. Walk two steps west. Search the next tile ahead.", 'Pyritehollow': 'Assay office: one nugget missing. The clerk blames the slope. The slope declined to comment.|Start just outside the Mart. Walk three steps east. Search the next tile ahead.', 'PellucidHall': 'League provisioner: one last PP Up for the climb. It is in the public cache, not for sale.|Start just outside the Center. Walk three steps east. Search the next tile ahead.', 'Drossmouth': "Grave tender's note: the tag is for a living traveler. Leave the offerings alone.|Start just outside the Mart. Walk three steps south. Search the next tile ahead.", 'Basaltholm': "Net menders' ledger: one pearl under the paving. Pay the finder, not the gull.|Start just outside the Mart. Walk three steps west. Search the next tile ahead.", 'Gypsumwick': 'Stage inventory: the Moon Stone is real. The moon on the ceiling is cardboard.|Start just outside the Mart. Walk three steps south. Search the next tile ahead.'}

def finish(m, scripts):
    for o in m['object_events']:
        if o.get('script') in DRY_POSTS:
            o['x'], o['y'] = DRY_POSTS[o['script']]
    name = m['name']
    if name not in TOWN_NOTES:
        return scripts
    sign = next(o['script'] for o in m['bg_events'] if o.get('script','').endswith(('_TownSign','_Sign')))
    hook = re.search(r'^' + re.escape(sign) + r'::\n(?:[^\n]+\n)*?\tend$', scripts, re.M)
    assert hook, sign
    folio = name + '_FieldNote'
    flag = f'FLAG_UNUSED_0x{0x264+SUPPLIES[name][0]:03X}'
    scripts = scripts[:hook.end()-4] + f'\tgoto_if_set {flag}, {folio}_Done\n\tmsgbox {folio}, MSGBOX_SIGN\n{folio}_Done:\n\tend' + scripts[hook.end():]
    pages = []
    for paragraph in TOWN_NOTES[name].split('|'):
        lines = textwrap.wrap(paragraph, 30)
        pages.extend(r"\n".join(lines[i:i+2]) for i in range(0,len(lines),2))
    return scripts + folio + ':\n\t.string "' + r"\p".join(pages) + '$"\n'
