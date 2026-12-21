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

## Status (21 Dec)

- **Interval unchanged, 74 ≤ a(7) ≤ 84.** No 75 and no new 74 class.
  Every 74 found (5 hits, about 2 thread-days of ILS in total) is the
  saved class.
- Exact local result: 100 far-family 73 classes have no 74 or 75 within
  11 exchanges (two implementations up to k=9).
- Running or pending at the time of writing:
  - E10 and E11 campaigns (logs build/a7/research/ml/e10.log, e11.log);
  - exchange sweep around 756 invariant seed classes
    (build/a7/research/patterns/neigh-2sym.log, neigh-1sym.log).
  After they finish, add their sets to the archive with archive.py and
  run `neigh.py 11 1 new` for new classes.

## How to resume

    d=build/a7/research/ml
    clang++ -std=c++17 -O3 -mcpu=native -pthread a7/research/ml/ils.cpp -o $d/ils
    # 75 hunt that logs every 73/74, restarts in known basins, seeds from a pool:
    P=0.01 NOVEL=1 NOVELMIN=73 KNOWN=a7/research/shared/archive7.txt ALL=1 LOGMIN=73 \
      RESTART=300000 [SYMG=7 PSYM=0.3] [INITS=pool.txt] $d/ils 7 75 SECONDS SEED THREADS out.sets > out.log
    python3 a7/research/shared/archive.py add TAG out.log
    python3 a7/research/patterns/neigh.py 11 1 new          # exact neighbourhoods of new classes
    .venv/bin/python a7/research/patterns/neigh_check.py 9 FIRST LAST   # independent check

Run multi-variable env configs under bash, not zsh (`env $cfg` does not
split in zsh).

## Next steps, ranked

1. **Diversity, not intensity.** Plain ILS saturates at about 90 known 73
   classes. Symmetric pairing (SYMG=7) gives about 3× more new classes.
   Compare E10 (invariant seeds) and E11 (crossover seeds) by new classes
   per thread-hour, then run the best mix for long periods. Sweep every
   new class exactly.
2. **Downstream-label learning** (E5 follow-up). Only worth it with a
   denser target than 74 hits, for example "reaches a new 73 class
   within H iterations" as the label for restart and seed choices.
3. **Near-symmetric 75s.** An exhaustive "A = S ∩ gS invariant" theorem
   needs complete invariant-74 lists, about 8.5 h for case 2 and far more
   for cases 3–5 (E8). Only feasible with much larger compute.
4. Dead ends this session: immediate-label move ranking, mod-7
   generators, CP-SAT orbit census, orbit-level ILS as a census.
