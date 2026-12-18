"""Pick one five-plane window per witness, using only row counts."""
from math import prod
from a7.test_views import bench, read, Path, root, check_output


def windows(jobs):
    views = [[p[d:]+p[:d] for p in s] for s in jobs for d in range(3)]
    data = ''.join(' '.join(map(str,[75,*(49*x+7*y+z for x,y,z in s)]))+'\n' for s in views)
    lines = check_output([root/'v7','2','0','counts'],input=data,text=True).splitlines()
    assert len(lines)==len(views)
    counts = [list(map(int,line.split())) for line in lines]
    for i in range(0,len(views),3):
        _,j,h = min((prod(counts[j][h:h+5]),j,h)
                    for j in range(i,i+3) for h in range(3))
        yield [(x-h,y,z) for x,y,z in views[j] if h<=x<h+5]


if __name__ == '__main__':
    jobs = list(windows([s for _,s in read(Path('a7/profile_masks.txt'))]))
    bench(jobs,2,500005)
