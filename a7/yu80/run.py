"""Resume disjoint Yu rectangles or replay recorded DFS starts."""

import argparse
from hashlib import sha256
from collections import Counter
from pathlib import Path
import subprocess

from plan import ROOT, TYPES, make


def shape(k):
    a, b, _ = sorted(k, reverse=True)
    return dict(M=1954, L=59287)[a], dict(M=15532, L=471860, K=4399596)[b]


def block(k):
    return (128, shape(k)[1]) if k in ("MML", "MLM") else (32, 2048)


def jobs(k):
    a, b = shape(k)
    n, m = block(k)
    for i in range(0, a, n):
        for j in range(0, b, m):
            yield i, j, min(n, a - i), min(m, b - j)


def check(lines, k, job, count):
    i, j, n, m = job
    a, b = shape(k)
    header, *body, end = lines
    assert header.split()[:6] == f"rect {k} 80 {i * b + j} {n} {m}".split()
    r = end.split()
    assert (
        len(r) == 31
        and r[:7] == f"RESULT {k} 80 {i * b + j} {count} {a * b} {n * m}".split()
    )
    assert len(body) == int(r[19])
    for line in body:
        tag, z, d, g, x, y, v = line.split()
        assert tag == "TRACE"
    return int(r[7])


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("action", choices=["audit", "cpu", "gpu"])
    p.add_argument("types", nargs="*")
    p.add_argument("--threads", type=int, default=4)
    p.add_argument("--seconds", type=int, default=600)
    p.add_argument("--limit", type=int)
    p.add_argument("--logs", type=Path, default=ROOT / "results")
    args = p.parse_args()
    if not __debug__:
        raise SystemExit("Run without Python optimization")
    rows = make()
    assert (
        sha256((ROOT / "p80.txt").read_bytes()).hexdigest()
        == "c07dcf17599761325f078d7aaf08ec4ba632609ef42091145cde4a0736b3f3d2"
    )
    assert (ROOT / "p80.txt").read_text() == "\n".join(rows) + "\n"
    counts = Counter(row[:3] for row in rows)
    types = args.types or TYPES[1:]
    assert set(types) <= set(TYPES[1:])
    if args.action == "audit":
        with subprocess.Popen(
            ["./tails", "p80.txt", "80"], cwd=ROOT, text=True, stdin=subprocess.PIPE
        ) as tails:
            for k in types:
                a, b = shape(k)
                pairs = raw = 0
                for path in args.logs.glob(k + "-*.log"):
                    _, i, j = path.stem.split("-")
                    i, j = int(i), int(j)
                    n, m = block(k)
                    assert (
                        0 <= i < a
                        and 0 <= j < b
                        and not i % n
                        and not j % m
                        and path.name == f"{k}-{i}-{j}.log"
                    )
                    job = i, j, min(n, a - i), min(m, b - j)
                    lines = path.read_text().splitlines()
                    raw += check(lines, k, job, counts[k])
                    pairs += job[2] * job[3]
                    for line in lines[1:-1]:
                        _, z, d, _, x, y, v = line.split()
                        print(k, z, d, x, y, v, file=tails.stdin)
                if pairs == a * b and k in ("MML", "MLM", "MMK", "MKM"):
                    assert (
                        raw
                        == dict(
                            MML=100133875, MLM=177477738, MMK=2820806339, MKM=6563362209
                        )[k]
                    )
                print(
                    k,
                    f"{pairs}/{a * b}",
                    raw,
                    "covered" if pairs == a * b else "open",
                    flush=True,
                )
            tails.stdin.close()
            assert tails.wait() == 0
        return
    args.logs.mkdir(exist_ok=True, parents=True)
    exe = "./host" if args.action == "cpu" else "./hybrid"
    done = 0
    with subprocess.Popen(
        [exe, str(args.threads), args.action],
        cwd=ROOT,
        text=True,
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
    ) as h:
        assert h.stdout.readline().strip() == "READY " + args.action
        print("positive", file=h.stdin, flush=True)
        assert h.stdout.readline().startswith("POSITIVE 74 ")
        for k in types:
            for job in jobs(k):
                if args.limit is not None and done >= args.limit:
                    break
                i, j, n, m = job
                path = args.logs / f"{k}-{i}-{j}.log"
                if path.exists():
                    check(path.read_text().splitlines(), k, job, counts[k])
                    continue
                cmd = f"rect {k} 80 {i * shape(k)[1] + j} {n} {m} {args.seconds} 4000000 512"
                print(cmd, file=h.stdin, flush=True)
                lines = [cmd]
                for line in h.stdout:
                    lines.append(line.strip())
                    if not line.startswith("TRACE "):
                        break
                if not lines[-1].startswith("RESULT "):
                    (path.with_suffix(".failed")).write_text("\n".join(lines) + "\n")
                    raise RuntimeError(lines[-1])
                check(lines, k, job, counts[k])
                tmp = path.with_suffix(".tmp")
                tmp.write_text("\n".join(lines) + "\n")
                tmp.replace(path)
                print(lines[-1], flush=True)
                done += 1
        print("quit", file=h.stdin, flush=True)
        assert h.wait() == 0


if __name__ == "__main__":
    main()
