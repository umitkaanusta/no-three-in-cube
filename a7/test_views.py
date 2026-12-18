"""Run from the root after building two_views.cpp for n = 3, 5, 7."""
from concurrent.futures import ThreadPoolExecutor
from itertools import chain
from pathlib import Path
from subprocess import check_output
from time import monotonic
from a7.test_rectangles import search, orbit
from a7.profile_check import read
from verify import check, load

root = Path('build/a7/views')


def run(n, jobs, mode, limit, emit=False):
    data = ''.join(' '.join(map(str, [len(s), *(n*n*x+n*y+z for x,y,z in s)]))+'\n'
                   for s in jobs)
    args = [root/f'v{n}', str(mode), str(limit)] + (['print'] if emit else [])
    lines = check_output(args, input=data, text=True, timeout=300).splitlines()
    answers, stats = [], []
    for line in lines:
        tag, *vals = line.split()
        if tag == 'SET':
            s = tuple(sorted(tuple(map(int,p)) for p in vals))
            assert check(n,s) == len(s)
            answers.append(s)
        else:
            assert tag == 'END'
            stats.append(tuple(map(int,vals)))
    assert len(stats) == len(jobs)
    return answers,stats


def control(n, known):
    groups = {}
    for s in known:
        key = tuple(sorted((x,p) for x,y,z in s for p in [(0,y),(1,z)]))
        groups[key] = s
    start = monotonic()
    answers,stats = run(n,list(groups.values()),2,0,True)
    assert sorted(answers) == sorted(known)
    print(n,len(groups),len(answers),sum(t[1] for t in stats),monotonic()-start,flush=True)


def bench(jobs,mode,limit):
    start = monotonic()
    with ThreadPoolExecutor(8) as pool:
        parts = list(pool.map(lambda j:run(7,jobs[j::8],mode,limit)[1],range(8)))
    stats = [parts[i%8][i//8] for i in range(len(jobs))]
    print(mode,limit,len(stats),list(map(sum,zip(*stats))),monotonic()-start,flush=True)
    (root/f'stats-{mode}-{limit}').write_text(''.join(' '.join(map(str,t))+'\n' for t in stats))


if __name__ == '__main__':
    out = check_output(['build/a7/slices','3','2','16','2','print'],text=True)
    three = {tuple(sorted(tuple(map(int,p)) for p in line.split()[1:]))
             for line in out.splitlines() if line.startswith('SET ')}
    five = set(chain.from_iterable(orbit(s) for s in search(40,2)))
    assert len(three)==2 and len(five)==4898
    control(3,three)
    control(5,five)
    control(7,{tuple(sorted(load('results/n7.txt')[1]))})
    jobs = [s for _,s in read(Path('a7/profile_masks.txt'))]
    for mode in range(3):
        bench(jobs[::16],mode,100000)
    bench(jobs,2,500000)
    group = jobs[::16]
    for k in (4,5,6):
        bench([[p for p in s if p[0]<k] for s in group],2,200000+k)
    bench([[p for p in s if p[0]<5] for s in group],2,5000000)
