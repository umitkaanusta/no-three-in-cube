"""Abstract matrix counts with x=2,3,4 of size 11 and both holes shared."""
from a7.count_free_views import ways,count
from itertools import product


def one_axis(extra):
    # Hold one hole fixed at 0. In each outer board one of the
    # remaining six entries is 1 and the other five are 2.
    total=0
    for a,b in product(range(1,7),repeat=2):
        room=(11,)+tuple(7+(a==i)+(b==i) for i in range(1,7))
        total+=ways(extra+(11,),tuple(sorted(room)))
    return total


if __name__=='__main__':
    per=4*one_axis((9,11,11,11))**2+6*one_axis((10,10,11,11))**2
    universe=count([],())
    print('per location',per,'both boundary bands',16*per,'universe',universe,
          'fraction',16*per/universe)
