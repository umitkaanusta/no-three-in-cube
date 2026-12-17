#!/usr/bin/env python3
"""gen_lean.py: write lean/NoThreeInCube.lean from witnesses/n9_117_*.txt."""
import glob
from verify import load
n, pts = load(glob.glob("witnesses/n9_117_*.txt")[0])
rows = [", ".join(f"({x},{y},{z})" for x, y, z in pts[i:i+9]) for i in range(0, len(pts), 9)]
open("lean/NoThreeInCube.lean", "w").write(open("lean/template.lean").read()
    .replace("POINTS", ",\n   ".join(rows)))
