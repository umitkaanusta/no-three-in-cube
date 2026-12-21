"""Prepare Yu v1.0 from the Zenodo ZIP in a local build directory."""

from pathlib import Path
import hashlib
import sys
from zipfile import ZipFile

root = Path("build/a7/yu80")
digest = "9cc238f1f92df3097b46d356f1f62423a6f4687f25aaf3119cd8d96ca4f0a4b3"


def prepare(archive):
    if hashlib.sha256(archive.read_bytes()).hexdigest() != digest:
        raise ValueError("Expected Zenodo 25471019 v1.0 verification ZIP")
    with ZipFile(archive) as z:
        for name in z.namelist():
            if name.endswith("/"):
                continue
            rel = name.removeprefix("M7-80/")
            if rel.startswith("runs/3/src/") and rel.endswith(
                (".cpp", ".hpp", ".cu", ".cuh", "nishida74.txt")
            ):
                dest = root / rel.removeprefix("runs/3/src/")
            elif rel in ("LICENSE-CODE.txt", "LICENSE.md"):
                dest = root / rel
            else:
                continue
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(z.read(name))
        (root / "tails.cpp").write_bytes(z.read("M7-80/checks/tails.cpp"))
        for job in ("ap", "full"):
            s = z.read(f"M7-80/runs/1/checks/bound84/{job}.cpp").decode()
            assert s.count("goal=81;") == 1
            s = (
                s.replace("../../src/ref/", "ref/")
                .replace("goal=81;", "goal=80;")
                .replace("quota=500000000LL", "quota=15000000000LL")
            )
            (root / f"{job}.cpp").write_text(s)


if __name__ == "__main__":
    prepare(Path(sys.argv[1]))
