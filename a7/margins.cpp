// Tally planar boards by the two vectors of line counts, with no quotients.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type"
#define main central_driver
#include "central.cpp"
#undef main
#pragma clang diagnostic pop
#include <map>
int main() {
    setup();
    int power=1;
    for(int j=0;j<N;j++) power*=3;
    vector<int> counts(power*power);
    for(int k=(N==7?9:0);k<=2*N;k++) {
        auto start=chrono::steady_clock::now();
        long long total=0;
        enumerate(0,k,[&](Mask m){
            int r=0,c=0;
            for(int j=0;j<N;j++) {
                r=3*r+pop(m&rowm[j]);
                c=3*c+pop(m&colm[j]);
            }
            counts[power*r+c]++;
            total++;
            return false;
        });
        vector<int> possible;
        for(int i=0;i<power;i++){
            int n=0;
            for(int v=i;v;v/=3) n+=v%3;
            if(n==k) possible.push_back(i);
        }
        map<int,int> histogram;
        for(int r:possible) for(int c:possible) histogram[counts[power*r+c]]++;
        printf("%d boards %lld vectors %zu zero %d min %d max %d %.3fs\n",k,total,possible.size(),
            histogram.count(0)?histogram.at(0):0,histogram.begin()->first,histogram.rbegin()->first,
            chrono::duration<double>(chrono::steady_clock::now()-start).count());
        fflush(stdout);
    }
}
