// Enumerate deletions from an axis-legal set with box maximum <=10.
// For each outside cell, list every k-deletion that permits its insertion.
// Any repair by k exchanges must occur in at least k of those lists.
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <vector>
using namespace std;
using M=__uint128_t;
int countbits(M a){return __builtin_popcountll(a)+__builtin_popcountll(a>>64);}
constexpr int B=42875+147;
M members[B],all;
vector<int> incident[343],pts;
bool used[343];
int cap(int i){return i<42875?9:2;}
struct Need{M set;int n;};
vector<Need> base,needs;
map<M,vector<int>> freq;
int outside,added[B],target;
long long joint,groups,solutions;
vector<int> trail;
void test(M keep,const vector<int>& candidates,int start){
    joint++;
    if(int(trail.size())==target){
        if(!solutions){
            printf("witness");
            for(int i=0;i<int(pts.size());i++)if(keep>>i&1)printf(" %d",pts[i]);
            for(int p:trail)printf(" %d",p);
            puts("");
        }
        solutions++;return;
    }
    for(int i=start;i+target-int(trail.size())<=int(candidates.size());i++){
        int p=candidates[i];
        bool ok=true;
        for(int j:incident[p])if(added[j]&&added[j]+countbits(keep&members[j])>=cap(j)){ok=false;break;}
        if(!ok)continue;
        for(int j:incident[p])added[j]++;
        trail.push_back(p);
        test(keep,candidates,i+1);
        trail.pop_back();
        for(int j:incident[p])added[j]--;
    }
}
long long nodes,hits,limit;
int best;
bool stopped;
void visit(M del,M freebits,int left){
    if(++nodes>limit){stopped=true;return;}
    if(countbits(freebits)<left)return;
    M branch=0;
    int smallest=100,lb=0;
    M packed=0;
    for(auto [s,n]:needs){
        int missing=n-countbits(del&s);
        if(missing<=0)continue;
        M choices=s&freebits;
        int size=countbits(choices);
        if(size<missing||missing>left)return;
        if(!(choices&packed)){
            packed|=choices;lb+=missing;
            if(lb>left)return;
        }
        if(size-missing<smallest){
            smallest=size-missing;branch=choices;
        }
    }
    if(!left){
        hits++;
        auto &v=freq[del];
        assert(v.empty()||v.back()<outside);
        v.push_back(outside);best=max(best,int(v.size()));return;
    }
    if(!branch)branch=freebits;
    // Partition on the first deleted member in branch.
    while(branch&&!stopped){
        M b=branch&-branch;
        branch^=b;freebits^=b;
        visit(del|b,freebits,left-1);
    }
}
int main(int argc,char**argv){
    if(argc!=3)return 1;
    int k=atoi(argv[1]);limit=atoll(argv[2]);
    int p;
    while(scanf("%d",&p)==1){
        assert(p>=0&&p<343&&!used[p]);used[p]=true;pts.push_back(p);
    }
    assert(pts.size()<=100&&k>0&&k<=int(pts.size()));
    all=(M(1)<<pts.size())-1;
    vector<int> t;
    for(int i=0;i<128;i++)if(countbits(i)==3)t.push_back(i);
    for(p=0;p<343;p++){
        int x=p/49,y=p/7%7,z=p%7,j=0;
        for(int a:t)for(int b:t)for(int c:t){
            if((a>>x&1)&&(b>>y&1)&&(c>>z&1))incident[p].push_back(j);
            j++;
        }
        incident[p].push_back(j+7*y+z);
        incident[p].push_back(j+49+7*x+z);
        incident[p].push_back(j+98+7*x+y);
    }
    for(int i=0;i<int(pts.size());i++)for(int j:incident[pts[i]])members[j]|=M(1)<<i;
    for(int j=0;j<B;j++)if(countbits(members[j])>cap(j))
        base.push_back({members[j],countbits(members[j])-cap(j)});
    auto start=chrono::steady_clock::now();
    for(p=0;p<343&&!stopped;p++)if(!used[p]){
        outside=p;needs.clear();
        for(int j:incident[p]){
            int n=countbits(members[j])+1-cap(j);
            if(n>0)needs.push_back({members[j],n});
        }
        needs.insert(needs.end(),base.begin(),base.end());
        sort(needs.begin(),needs.end(),[](Need a,Need b){
            return countbits(a.set)-a.n<countbits(b.set)-b.n;
        });
        visit(0,all,k);
    }
    target=k;
    if(!stopped)for(const auto &[m,v]:freq)if(int(v.size())>=target){
        groups++;
        test(all^m,v,0);
    }
    printf("groups %lld joint %lld solutions %lld\n",groups,joint,solutions);
    printf("k %d nodes %lld pairs %lld distinct %zu max %d seconds %.4f %s\n",
        k,nodes,hits,freq.size(),best,chrono::duration<double>(chrono::steady_clock::now()-start).count(),
        stopped?"CAPPED":"done");
}
