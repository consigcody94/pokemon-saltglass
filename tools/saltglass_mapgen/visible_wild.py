"""Visible wild Pokemon (Legends / Scarlet-Violet style) on every route with grass encounters.

Four species from the route's own encounter table wander in the tall grass. Talk to one to
battle it; it then vanishes (temp flag) until the player re-enters the route. Random
tall-grass encounters still happen as normal. Run from world_spec after survey_quests.apply().
"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
import kit  # noqa: E402
import survey_quests as sq  # noqa: E402

FLAGS = ["FLAG_TEMP_1A", "FLAG_TEMP_1B", "FLAG_TEMP_1C", "FLAG_TEMP_1D"]
TALL = 13


def _tall_cells(m):
    w, h, v = sq._layout_blocks(m)
    taken = sq._taken(m)
    out = []
    for y in range(3, h - 3):
        for x in range(3, w - 3):
            b = v[y * w + x]
            if (b & 0x3FF) == TALL and ((b >> 10) & 3) == 0 and (x, y) not in taken:
                if not any((x + dx, y + dy) in taken for dx in (-2, -1, 0, 1, 2) for dy in (-2, -1, 0, 1, 2)):
                    out.append((x, y))
    return out


def apply(MAPS, tables):
    import re
    by_id = {"MAP_" + re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", m["name"]).upper(): m for m in MAPS}
    for mp, (label, rate, mons) in tables.items():
        m = by_id.get(mp)
        if not m or any(k in mp for k in ("CAVERN", "SANCTUM")):
            continue
        cells = _tall_cells(m)
        if not cells:
            continue
        seen, picks = set(), []
        for sp, a, b in mons:                         # distinct species, common slots first
            if sp not in seen:
                seen.add(sp)
                picks.append((sp, b))
        picks = picks[:4]
        step = max(1, len(cells) // (len(picks) + 1))
        n = m["name"]
        body = ""
        for k, (sp, lvl) in enumerate(picks):
            x, y = cells[min(len(cells) - 1, (k + 1) * step)]
            lab = f"{n}_EventScript_Wild{k}"
            m.setdefault("objects", []).append(dict(gfx=f"OBJ_EVENT_GFX_SPECIES({sp})", x=x, y=y,
                                                    move="MOVEMENT_TYPE_WANDER_AROUND", rx=2, ry=2,
                                                    script=lab, flag=FLAGS[k]))
            body += f"""{lab}::
	lock
	faceplayer
	getpartysize
	goto_if_eq VAR_RESULT, 0, {n}_EventScript_WildNoMon
	playmoncry SPECIES_{sp}, CRY_MODE_ENCOUNTER
	waitmoncry
	setwildbattle SPECIES_{sp}, {lvl}
	dowildbattle
	setflag {FLAGS[k]}
	removeobject VAR_LAST_TALKED
	release
	end

"""
        body += f"""{n}_EventScript_WildNoMon::
	msgbox {n}_Text_WildNoMon, MSGBOX_DEFAULT
	release
	end

{n}_Text_WildNoMon:
	.string "It looks wild. Too dangerous to go\\nnear it without a POKeMON.$"

"""
        sq.add_script(m, body)
