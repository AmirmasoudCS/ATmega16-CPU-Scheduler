"""Compare the timing metrics of the policies found in a terminal log.

Usage: python tools/compare.py logs/all.txt

A run is reported when the POLICY button ends it, so press the button after
the last policy too.
"""
import re
import sys
from pathlib import Path

import matplotlib.pyplot as plt

METRICS = ["Waiting", "Turnaround", "Response"]

path = sys.argv[1]
with open(path, encoding="utf-8", errors="ignore") as f:
    text = f.read()

results = {}
name = None
for header, report in re.findall(r"#([A-Z][^;\r\n]*);|@([0-9,]+);", text):
    if header:
        name = header.split(" Q:")[0].strip()
    elif name:
        values = [int(v) for v in report.split(",")]
        if len(values) == 13:
            results[name] = values  # a later run replaces an earlier one

if not results:
    sys.exit(f"No timing reports found in {path}")

names = list(results)
fig, grid = plt.subplots(2, 2, figsize=(12, 9))
axes = list(grid.flat)   # left to right, top to bottom

for m, (ax, metric) in enumerate(zip(axes, METRICS)):
    for task in range(3):
        x = [i + (task - 1) * 0.27 for i in range(len(names))]
        bars = ax.bar(x, [results[n][task * 3 + m] for n in names], 0.27,
                      label=f"Task {task + 1}")
        ax.bar_label(bars, fontsize=7)
    ax.set_title(f"Average {metric.lower()} time")
    ax.set_xticks(range(len(names)), names, rotation=30, ha="right")
    ax.set_ylabel("Ticks (10 ms)")

# The three time charts share one scale: the largest value of all of them + 10.
top = max(max(values[:9]) for values in results.values()) + 10
for ax in axes[:3]:
    ax.set_ylim(0, top)

axes[0].legend()

# CPU share is a percentage, so runs of different lengths stay comparable.
ax = axes[3]
totals = [max(results[n][9], 1) for n in names]
shares = [[100 * results[n][10 + t] / total for n, total in zip(names, totals)]
          for t in range(3)]
shares.append([100 - sum(column) for column in zip(*shares)])
bottom = [0] * len(names)
for label, share, color in zip(["Task 1", "Task 2", "Task 3", "Idle"],
                               shares, ["C0", "C1", "C2", "lightgray"]):
    bars = ax.bar(names, share, bottom=bottom, label=label, color=color)
    ax.bar_label(bars, fmt="%.0f", label_type="center", fontsize=7)
    bottom = [b + s for b, s in zip(bottom, share)]
ax.set_title("CPU time share")
ax.set_ylabel("% of the run")
ax.set_xticks(range(len(names)),
              [f"{n}\n{results[n][9] / 100:.0f} s" for n in names],
              rotation=30, ha="right")
ax.legend(fontsize=7)
plt.tight_layout()

out_dir = Path(__file__).resolve().parent.parent / "docs" / "comparison"
out_dir.mkdir(parents=True, exist_ok=True)
out_file = out_dir / (Path(path).stem + ".png")
plt.savefig(out_file, dpi=150)

for n, v in results.items():
    means = [sum(v[m::3]) / 3 for m in range(3)]
    print(f"{n:16}" + "  ".join(f"{k}={x:.1f}" for k, x in zip(METRICS, means)))
    print(f"{'':16}ran {v[9] / 100:.1f} s, CPU busy "
          f"{100 * sum(v[10:13]) / max(v[9], 1):.1f}%")
print(f"Saved {out_file}")