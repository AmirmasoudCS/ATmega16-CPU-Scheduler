"""Draw a Gantt chart from the text shown in the Proteus Virtual Terminal.

Usage: python tools/gantt.py log.txt [ticks]
"""
import sys
from pathlib import Path

import matplotlib.pyplot as plt

ROWS = {"1": "Task 1", "2": "Task 2", "3": "Task 3", ".": "Idle"}

path = sys.argv[1]
limit = int(sys.argv[2]) if len(sys.argv) > 2 else 200

with open(path, encoding="utf-8", errors="ignore") as f:
    slots = [c for c in f.read().split("#")[-1] if c in ROWS][:limit]

fig, ax = plt.subplots(figsize=(14, 3))

for row, key in enumerate(ROWS):
    bars = [(tick, 1) for tick, c in enumerate(slots) if c == key]
    ax.broken_barh(bars, (row - 0.4, 0.8), color=f"C{row}")

ax.set_yticks(range(len(ROWS)), list(ROWS.values()))
ax.invert_yaxis()
ax.set_xlabel("Tick (10 ms)")
ax.set_title(path)
plt.tight_layout()
out_dir = Path(__file__).resolve().parent.parent / "docs" / "gantt"
out_dir.mkdir(parents=True, exist_ok=True)
out_file = out_dir / (Path(path).stem + ".png")
plt.savefig(out_file, dpi=150)
print(f"Saved {out_file}")