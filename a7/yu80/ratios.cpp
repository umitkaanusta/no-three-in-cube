#include <cassert>
// Deterministic sample of endpoint pairs. Build against Yu's extracted reference code.
#define main earlier_slabs_main
#include "ref/base/slabs.cpp"
#undef main
#include <random>

int main() {
    model(0); prepare(); planar(0,0,0,1);
    auto &pool = planes[13];
    vector<Mask> reps;
    for (Mask x : pool) {
        bool keep = true;
        for (int t=1; t<8; ++t) if (transform(x,t)<x) keep=false;
        if (keep) reps.push_back(x);
    }
    assert(pool.size()==15532 && reps.size()==1954);
    for (auto [a,b] : vector<pair<int,int>>{{1,1},{1,2},{1,3},{1,4},{1,5},{2,3}}) {
        mt19937 rng(75);
        long long hits=0;
        for (int trial=0; trial<16384; ++trial) {
            Mask x=reps[rng()%reps.size()], y=pool[rng()%pool.size()], ban=0;
            for (Mask u=x; u; u&=u-1) for (Mask v=y; v; v&=v-1) {
                int i=low(u), j=low(v);
                int r=b*(i/7)+a*(j/7), c=b*(i%7)+a*(j%7);
                if (r%(a+b)==0 && c%(a+b)==0) ban |= one(7*(r/(a+b))+c/(a+b));
            }
            for (Mask middle : pool) hits += !(ban & middle);
        }
        cout << a << " " << b << " " << hits << " " << hits/16384.0 << endl;
    }
}
