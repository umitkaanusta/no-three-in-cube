#!/bin/sh
# Checks the Lean proof (about a second). Needs elan. No Mathlib.
cd "$(dirname "$0")" && PATH="$HOME/.elan/bin:$PATH" lean +leanprover/lean4:v4.24.0 ThreeSums.lean
