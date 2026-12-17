#!/usr/bin/env python3
"""Write lean/NoThreeInCube.lean: the template with the 117 points filled in."""
import glob

from verify import load

POINTS_PER_ROW = 9

_, points = load(glob.glob("witnesses/n9_117_*.txt")[0])
rows = [", ".join(f"({x},{y},{z})" for x, y, z in points[i:i + POINTS_PER_ROW])
        for i in range(0, len(points), POINTS_PER_ROW)]

with open("lean/template.lean") as f:
    template = f.read()
with open("lean/NoThreeInCube.lean", "w") as f:
    f.write(template.replace("POINTS", ",\n   ".join(rows)))
