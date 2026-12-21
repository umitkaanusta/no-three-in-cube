"""Compare the two-plane partition with actual endpoint sets from fast_slices."""
import os
import re
import subprocess


def solutions(binary, n, k, **options):
    env = os.environ.copy()
    for name in ['MIN_PAIRS', 'MAX_PAIRS', 'MIN_PEAK', 'STRIDE', 'LEARN', 'SAMPLE']:
        env.pop(name, None)
    env.update(AXIS='0', **options)
    output = subprocess.check_output(
        [f'build/a7/{binary}', str(n), '4', str(k), '4', 'print'],
        env=env, text=True, timeout=60)
    results = {tuple(sorted(s.split()[1:])) for s in output.splitlines() if s.startswith('SET ')}
    if len(results) != int(re.search(r'(\d+) sets', output.splitlines()[-1])[1]):
        raise ValueError('Mismatch between printed solutions and count')
    return results


def test(n, k):
    def sizes(points):
        d = sum(y == z for x, y, z in points) // 2
        m = sum(int(x) == n // 2 for x, y, z in points) // 2
        return d+m, max(d, m)

    sets = solutions('fast_slices', n, k)
    counts = {s: sizes(s) for s in sets}
    for options in [{}, {'LEARN': '1'}]:
        for i in range(2*n-1):
            expected = {s for s, (total, _) in counts.items() if total == i}
            got = solutions('backbone', n, k, MIN_PAIRS=str(i), MAX_PAIRS=str(i), **options)
            if expected != got:
                raise ValueError((n, k, i, options))
        expected = {s for s, (total, peak) in counts.items() if total <= n and peak >= n//2}
        got = solutions('backbone', n, k, MAX_PAIRS=str(n), MIN_PEAK=str(n//2), **options)
        if expected != got:
            raise ValueError((n, k, 'peak', options))
    print(f'n={n} k={k} matched {len(sets)} endpoint sets')


if __name__ == '__main__':
    for params in [(3, 7), (3, 11), (5, 39), (5, 37)]:
        test(*params)
