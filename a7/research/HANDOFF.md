# Research program handoff (three tracks, started 21 Dec 2026)

Read [EXPERIMENTS.md](EXPERIMENTS.md) for every experiment record and
[WRITEUP.md](WRITEUP.md) for the verified conclusions. The main notebook
is [../HANDOFF.md](../HANDOFF.md). Interval unchanged: **74 ≤ a(7) ≤ 84**.

## Layout

- `ml/`: constructive search (Track A).
  - [ts.cpp](ml/ts.cpp): penalty tabu.
  - [ils.cpp](ml/ils.cpp): legal-space ILS, the main engine. Optional
    feature logging (`DATA=`) and linear guidance (`MODEL=`, `BETA=`).
  - [sweep.sh](ml/sweep.sh): parameter sweeps.
  - [rank_pilot.py](ml/rank_pilot.py): forced-cell outcome models.
- `compression/`: representation and structure (Track B).
  - [structure.py](compression/structure.py).
- `patterns/`: certified local exclusions and forbidden patterns (Track C).
  - [neigh.py](patterns/neigh.py): exact exchange neighbourhoods via
    ../distance.cpp.
- `shared/`: helpers.
  - [sets.py](shared/sets.py): parse and verify solver output.
  - [canon.py](shared/canon.py): canonical form and overlap with the 74.
  - [archive.py](shared/archive.py) and **[archive7.txt](shared/archive7.txt)**:
    every verified class of size ≥ 73, canonical, with overlap to the 74
    and its source.
- Generated data: build/a7/research/ (binaries, logs, datasets).
- ML packages live in a separate venv, build/a7/research/venv (numpy,
  scikit-learn, LightGBM, OR-Tools). The project .venv is untouched.

## State and next steps

See the "Status" section at the end of EXPERIMENTS.md, which is updated
after every experiment.
