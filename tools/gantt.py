"""Draw a Gantt chart from the text shown in the Proteus Virtual Terminal.

Usage: python tools/gantt.py log.txt [ticks_per_run]

Each restart in the log starts with "#NAME;". A dashed line marks where
the policy changes.
"""
import re
import sys
from pathlib import Path

import matplotlib.pyplot as plt

ROWS = {"1": "Task 1", "2": "Task 2", "3": "Task 3", ".": "Idle"}

path = sys.argv[1]
limit = int(sys.argv[2]) if len(sys.argv) > 2 else 200

with open(path, encoding="utf-8", errors="ignore") as f:
    # "@...;" lines are timing reports (see compare.py), not ticks
    text = re.sub(r"@[^;]*;", "", f.read())

# [before first header, name, slots, name, slots, ...]
parts = re.split(r"#(?:([A-Z][^;\r\n]*);)?", text)
runs = []
for name, body in zip([None] + parts[1::2], parts[0::2]):
    slots = [c for c in body if c in ROWS][:limit]
    if slots:
        runs.append(((name or "Unknown").strip(), slots))

if not runs:
    sys.exit(f"No ticks found in {path}")

total = sum(len(slots) for _, slots in runs)
fig, ax = plt.subplots(figsize=(max(14, total / 15), 3.5))

start = 0
for name, slots in runs:
    for row, key in enumerate(ROWS):
        bars = [(start + tick, 1) for tick, c in enumerate(slots) if c == key]
        ax.broken_barh(bars, (row - 0.4, 0.8), color=f"C{row}")
    if start:
        ax.axvline(start, color="black", linestyle="--", linewidth=1)
    # x is in ticks, y is a fraction of the axes height (just above the plot)
    ax.text(start + 1, 1.02, name, transform=ax.get_xaxis_transform())
    start += len(slots)

ax.set_xlim(0, total)
ax.set_yticks(range(len(ROWS)), list(ROWS.values()))
ax.invert_yaxis()
ax.set_xlabel("Tick (10 ms)")
ax.set_title(Path(path).name, pad=24)
plt.tight_layout()

out_dir = Path(__file__).resolve().parent.parent / "docs" / "gantt"
out_dir.mkdir(parents=True, exist_ok=True)
out_file = out_dir / (Path(path).stem + ".png")
plt.savefig(out_file, dpi=150)
print(f"Saved {out_file}")