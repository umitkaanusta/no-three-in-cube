#!/bin/sh
# Run from anywhere. Lean and leanc must be on PATH (or installed by elan).
set -eu
cd "$(dirname "$0")"
if ! command -v lean >/dev/null; then export PATH="$HOME/.elan/bin:$PATH"; fi
export LEAN_PATH=.
mkdir -p ../build
case "${1:-9}" in
  9|all|large) ;;
  *) echo "usage: sh lean/check.sh [9|large|all]" >&2; exit 2 ;;
esac
lean -o NoThreeInCube.olean NoThreeInCube.lean
if [ "${1:-9}" = all ]; then
    echo 'Checking the other four witnesses in the kernel'
    lean -j1 OtherWitnesses.lean
fi
case "$(uname -s)" in
  Darwin) lib=../build/Planes.dylib ;;
  *) lib=../build/Planes.so ;;
esac
# The shared library only contains code generated from Planes.lean.
lean -o Planes.olean -c ../build/Planes.c Planes.lean
leanc -DLEAN_EXPORTING -O3 -fPIC -shared -o "$lib" ../build/Planes.c
lean -o Coverage.olean Coverage.lean
lean -o Layers.olean Layers.lean
if [ "${1:-9}" != large ]; then
    echo 'Checking the full layers at side nine'
    lean -j8 --load-dynlib="$lib" -o Test9.olean Test9.lean
    lean -o UpperNine.olean UpperNine.lean
fi
if [ "${1:-9}" != 9 ]; then
    echo 'Checking full layers at sides ten and eleven. This is the expensive step.'
    lean -o Counts.olean Counts.lean
    lean -j8 --load-dynlib="$lib" -o Chains.olean Chains.lean
    lean -o UpperLarge.olean UpperLarge.lean
fi
