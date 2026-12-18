// Construct 75-cell witnesses for the coordinate-plane relaxation.
// Input: pairs of deficit heights for each axis (six integers per job).
// Output: steps and sorted cells (49*x+7*y+z), one line per job.
// A negative step count means the attempt failed. It proves nothing.
#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <thread>
#include <vector>
using namespace std;
using Profile = array<int,6>;
using Set = array<int,75>;
vector<int> through[343], lines[5000];
int axes[343][3];

struct Walk {
    int hit[343]{}, count[5000]{}, size[21]{}, target[21]{}, excess=0;
    int selected[343], pos[343], available[343], index[343], k=0, n=343;
    mt19937 rng;
    Walk(const Profile &p, int seed):rng(seed) {
        for(int i=0;i<n;i++) available[i]=index[i]=i;
        fill(target,target+21,11);
        for(int i=0;i<6;i++) target[7*(i/2)+p[i]]--;
    }
    // One block per full line and one for the cell's own occupancy.
    void block(int u) {
        if(!hit[u]++) {
            int z=available[--n];
            available[index[u]]=z;
            index[z]=index[u];
        }
    }
    void allow(int u) {
        if(!--hit[u]) {
            available[n]=u;
            index[u]=n++;
        }
    }
    void add(int u) {
        block(u);
        pos[u]=k;
        selected[k++]=u;
        for(int l:through[u]) if(++count[l]==2)
            for(int v:lines[l]) block(v);
        for(int d:axes[u]) excess+=(++size[d]>target[d]);
    }
    void drop(int u) {
        int z=selected[--k];
        selected[pos[u]]=z;
        pos[z]=pos[u];
        allow(u);
        for(int l:through[u]) if(--count[l]==1)
            for(int v:lines[l]) allow(v);
        for(int d:axes[u]) excess+=(size[d]-- >target[d] ? -1:0);
    }
    int run(int steps, Set &out) {
        for(int t=0;t<steps;t++) {
            if(k==75 && !excess) {
                copy(selected,selected+75,out.begin());
                sort(out.begin(),out.end());
                return t;
            }
            int old=excess,delta=0,u=-1,v=-1;
            int kind=rng()%100;
            if(kind<70 && k>0) {
                u=selected[rng()%k]; drop(u);
                v=available[rng()%n]; add(v);
            } else if(kind<88 && n && k<75) {
                v=available[rng()%n]; add(v); delta=-1;
            } else if(k && kind>=88) {
                u=selected[rng()%k]; drop(u); delta=1;
            } else continue;
            double cool=double(t%40000)/40000;
            double de=(excess-old)*(0.9+cool*2.3)+delta*(4+cool*3.5);
            if(de>0 && rng()*0x1p-32>exp(-de)) {
                if(v>=0) drop(v);
                if(u>=0) add(u);
            }
        }
        return -1;
    }
};
int main(int argc,char **argv) {
    if(argc!=5) return 2;
    FILE *f=fopen(argv[1],"r");
    if(!f) return 2;
    int k,u,nl=0;
    while(fscanf(f,"%d",&k)==1) {
        if(nl>=5000 || k<3 || k>7) abort();
        for(int i=0;i<k;i++) {
            if(fscanf(f,"%d",&u)!=1 || u<0 || u>=343) abort();
            through[u].push_back(nl);
            lines[nl].push_back(u);
        }
        nl++;
    }
    fclose(f);
    int steps=atoi(argv[2]),restarts=atoi(argv[3]),threads=atoi(argv[4]);
    if(!nl || steps<1 || restarts<1 || threads<1) return 2;
    for(int i=0;i<343;i++) axes[i][0]=i/49,axes[i][1]=7+i/7%7,axes[i][2]=14+i%7;
    vector<Profile> jobs;
    Profile p;
    while(scanf("%d%d%d%d%d%d",&p[0],&p[1],&p[2],&p[3],&p[4],&p[5])==6) {
        for(int i:p) if(i<0 || i>=7) abort();
        jobs.push_back(p);
    }
    vector<Set> answers(jobs.size());
    vector<long long> visits(jobs.size(),-1);
    auto start=chrono::steady_clock::now();
    atomic<int> cursor{0};
    vector<thread> pool;
    for(int i=0;i<threads;i++) pool.emplace_back([&]{
        for(size_t j;(j=cursor++)<jobs.size();) {
            unsigned seed=1;
            for(int v:jobs[j]) seed=7*seed+v;
            for(int r=0;r<restarts;r++) {
                Walk w(jobs[j],seed+r*1234567u);
                int t=w.run(steps,answers[j]);
                if(t>=0) {visits[j]=1LL*r*steps+t;break;}
            }
        }
    });
    for(auto &w:pool) w.join();
    long long all=0;
    int success=0;
    for(size_t i=0;i<jobs.size();i++) {
        all+=visits[i]<0?1LL*steps*restarts:visits[i];
        success+=visits[i]>=0;
        printf("%lld",visits[i]);
        if(visits[i]>=0) for(int v:answers[i]) printf(" %d",v);
        puts("");
    }
    fprintf(stderr,"%d/%zu steps %lld %.4fs\n",success,jobs.size(),all,
            chrono::duration<double>(chrono::steady_clock::now()-start).count());
}
