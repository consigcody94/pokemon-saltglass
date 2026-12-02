#!/usr/bin/env python3
"""Tiny client for saltglass-control.lua (127.0.0.1:18825).
  python3 tools/qa/play.py "SEQ 1:4:20,1:4:20"     # raw command
Keys: A=1 B=2 SELECT=4 START=8 RIGHT=16 LEFT=32 UP=64 DOWN=128 R=256 L=512
"""
import json
import socket
import sys

KEYS = {"A": 1, "B": 2, "SELECT": 4, "START": 8, "RIGHT": 16, "LEFT": 32, "UP": 64, "DOWN": 128, "R": 256, "L": 512}


def _cmd_once(line, timeout=120):
    s = socket.create_connection(("127.0.0.1", 18825), timeout=timeout)
    s.sendall((line + "\n").encode())
    buf = b""
    while not buf.endswith(b"\n"):
        chunk = s.recv(65536)
        if not chunk:
            break
        buf += chunk
    s.close()
    return buf.decode().strip()


def cmd(line, timeout=120, tries=6):
    """Send one command; retry on the control socket's occasional resets."""
    import time
    for k in range(tries):
        try:
            return _cmd_once(line, timeout)
        except (ConnectionResetError, ConnectionRefusedError, BrokenPipeError, socket.timeout):
            if k == tries - 1:
                raise
            time.sleep(0.5 + k)


def press(seq):
    """seq: list of (key or 'WAIT', hold_frames, settle_frames)."""
    parts = []
    for k, h, st in seq:
        parts.append(f"{KEYS.get(k, 0)}:{max(1, h)}:{st}")
    out = []
    for i in range(0, len(parts), 60):
        out.append(cmd("SEQ " + ",".join(parts[i:i + 60])))
    return out[-1]


def state():
    r = cmd("STATE")
    return json.loads(r.split(" ", 2)[2]) if r.startswith("OK state") else r


if __name__ == "__main__":
    print(cmd(" ".join(sys.argv[1:])))
