#!/usr/bin/env python3
"""Turn a transcribed (basic-pitch) MIDI into a GBA-ready, looping, 5-channel MIDI for mid2agb.

Channels: 0 lead, 1 harmony, 2 bass, 3 pad/strings, 4 drums (rs drumset keys 36 kick, 38 snare, 42 hat, 46 open hat).
Voicegroup: cycling (programs: 73 flute, 46 harp, 35 fretless bass, 48 strings keysplit, 0 drumset).
Usage: PYTHONPATH=/Volumes/USB/cache/pylibs python3 tools/music/midi_to_gba.py in.mid out.mid BPM [drums: none|light|march|drive]
"""
import sys
import mido

TPB = 24
STEP = 6          # 1/16 note in ticks
LEAD, HARM, BASS, PAD, DRUM = 0, 1, 2, 3, 4
PROG = {LEAD: 73, HARM: 46, BASS: 35, PAD: 48, DRUM: 0}
VOL = {LEAD: 100, HARM: 80, BASS: 96, PAD: 60, DRUM: 80}


def load_notes(path, bpm):
    m = mido.MidiFile(path)
    # basic-pitch writes tempo 120; recompute seconds -> ticks at the track's real bpm
    sec_per_beat = 60.0 / bpm
    notes = []
    for tr in m.tracks:
        t = 0.0
        on = {}
        tempo = 500000
        for msg in tr:
            t += mido.tick2second(msg.time, m.ticks_per_beat, tempo)
            if msg.type == "set_tempo":
                tempo = msg.tempo
            elif msg.type == "note_on" and msg.velocity > 0:
                on[msg.note] = (t, msg.velocity)
            elif msg.type in ("note_off", "note_on") and msg.note in on:
                s, v = on.pop(msg.note)
                notes.append((s / sec_per_beat * TPB, (t - s) / sec_per_beat * TPB, msg.note, v))
    return sorted(notes)


def quant(x):
    return int(round(x / STEP)) * STEP


def build(notes, bars):
    total = bars * 4 * TPB
    # quantize and trim to loop length
    q = []
    for s, d, n, v in notes:
        s, d = quant(s), max(STEP, quant(d))
        if s >= total:
            continue
        d = min(d, total - s)
        q.append((s, d, n, v))
    # group by onset
    by = {}
    for s, d, n, v in q:
        by.setdefault(s, []).append((n, d, v))
    out = {c: [] for c in (LEAD, HARM, BASS, PAD)}
    for s, grp in sorted(by.items()):
        grp.sort()
        lo, hi = grp[0], grp[-1]
        if lo[0] < 60:
            out[BASS].append((s, lo[1], max(28, lo[0]) if lo[0] >= 28 else lo[0] + 12, lo[2]))
            grp = grp[1:]
        if grp:
            top = grp[-1]
            note = top[0]
            while note < 60:          # keep the melody in the lead register even for bass-heavy transcriptions
                note += 12
            out[LEAD].append((s, top[1], note, top[2]))
            grp = grp[:-1]
        elif lo[0] < 60:
            # only a bass note at this onset: double it up two octaves on the lead so the tune is audible
            out[LEAD].append((s, lo[1], lo[0] + 24 if lo[0] + 24 < 96 else lo[0] + 12, lo[2]))
        for n, d, v in grp[-2:]:
            out[HARM].append((s, d, n, v))
        for n, d, v in grp[:-2]:
            out[PAD].append((s, max(d, 4 * STEP), n, v))
    return out, total


def drums(style, total):
    ev = []
    if style == "none":
        return ev
    for bar in range(total // (4 * TPB)):
        b = bar * 4 * TPB
        beat = TPB
        if style in ("light", "march", "drive"):
            for i in range(4):
                if style != "light" or i in (0, 2):
                    ev.append((b + i * beat, 6, 36 if i % 2 == 0 else 38, 90))
            for i in range(8):
                ev.append((b + i * beat // 2, 3, 42, 55 if i % 2 else 70))
        if style == "drive":
            for i in range(4):
                ev.append((b + i * beat + beat // 2, 3, 36, 70))
            ev.append((b + 3 * beat, 6, 38, 100))
        if style == "march" and bar % 4 == 3:
            ev.append((b + 3 * beat + beat // 2, 6, 46, 80))
    return ev


def write(out, drum_ev, total, bpm, path):
    mid = mido.MidiFile(type=1, ticks_per_beat=TPB)
    t0 = mido.MidiTrack()
    t0.append(mido.MetaMessage("set_tempo", tempo=int(60_000_000 / bpm), time=0))
    t0.append(mido.MetaMessage("marker", text="[", time=0))
    t0.append(mido.MetaMessage("marker", text="]", time=total))
    mid.tracks.append(t0)

    def track(ch, events):
        tr = mido.MidiTrack()
        tr.append(mido.Message("program_change", channel=ch, program=PROG[ch], time=0))
        tr.append(mido.Message("control_change", channel=ch, control=7, value=VOL[ch], time=0))
        evs = []
        for s, d, n, v in events:
            evs.append((s, 1, mido.Message("note_on", channel=ch, note=min(127, n), velocity=min(127, max(40, v)))))
            evs.append((s + d, 0, mido.Message("note_off", channel=ch, note=min(127, n), velocity=0)))
        evs.sort(key=lambda e: (e[0], e[1]))
        last = 0
        for t, _, m in evs:
            m.time = t - last
            last = t
            tr.append(m)
        mid.tracks.append(tr)

    for ch in (LEAD, HARM, BASS, PAD):
        track(ch, out[ch])
    track(DRUM, [(s, d, n, v) for s, d, n, v in drum_ev])
    mid.save(path)
    return {ch: len(out[ch]) for ch in out} | {DRUM: len(drum_ev)}


if __name__ == "__main__":
    src, dst, bpm = sys.argv[1], sys.argv[2], float(sys.argv[3])
    style = sys.argv[4] if len(sys.argv) > 4 else "light"
    notes = load_notes(src, bpm)
    beats = max((s + d for s, d, _, _ in notes), default=0) / TPB
    bars = max(8, int(beats // 4) // 2 * 2)   # even bar count, at least 8
    bars = min(bars, 16)
    out, total = build(notes, bars)
    counts = write(out, drums(style, total), total, bpm, dst)
    print(f"{dst}: {bars} bars, {bpm:.0f} bpm, notes per channel {counts}")
