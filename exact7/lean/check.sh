#!/bin/sh
# Checks everything in this folder with Lean 4.24.0 (no Mathlib). Compiled files go to build/exact7.
set -eu
cd "$(dirname "$0")"
command -v lean >/dev/null || export PATH="$HOME/.elan/bin:$PATH"
mkdir -p ../../build/exact7
out=$(cd ../../build/exact7 && pwd)
export LEAN_PATH="$out"
python3 gen_cert.py
python3 gen_tree.py
# The shared file is slow (about 45 s), so it is rebuilt only after a change.
if [ ! "$out/NoThreeInCube.olean" -nt ../../lean/NoThreeInCube.lean ]; then
  (cd ../../lean && lean -o "$out/NoThreeInCube.olean" NoThreeInCube.lean >/dev/null)
fi
lean -o "$out/Exact7.olean" Exact7.lean
lean -o "$out/Check.olean" Check.lean
lean -o "$out/Cert25.olean" Cert25.lean &
one=$!
lean -o "$out/Side3.olean" Side3.lean
wait $one
