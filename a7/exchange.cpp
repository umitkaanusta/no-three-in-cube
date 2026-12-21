// Search for small exchanges around a given legal set. For each deletion
// budget k, can k+gain outside points have all their old secants broken?
// Necessary condition only: no constraints between outside points here.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <vector>
using namespace std;

using Point=array<int,3>;
using Mask=unsigned __int128;
struct Candidate {
    int id;
    vector<Mask> pairs;
};
vector<Candidate> outside;
vector<Point> seed;
int budget,need;
long long nodes[128]{},leaves;

bool collinear(Point a,Point b,Point c){
    for(int i=0;i<3;i++)for(int j=0;j<i;j++)
        if((b[i]-a[i])*(c[j]-a[j])!=(b[j]-a[j])*(c[i]-a[i]))return false;
    return true;
}

struct Item {int id,cost;};
void search(Mask deleted,int left,int want,const Item *pool,int n){
    nodes[left]++;
    Item eligible[343];
    int count=0,free=0;
    for(int i=0;i<n;i++){
        auto &p=outside[pool[i].id];
        int cost=0;
        for(Mask e:p.pairs)if(!(e&deleted)&&++cost>left)break;
        if(cost>left)continue;
        if(!cost)free++;
        else eligible[count++]={pool[i].id,cost};
    }
    want-=free;
    if(want<=0){
        leaves++;
        printf("RELAXED");
        for(int i=0;i<int(seed.size());i++)if(deleted>>i&1)printf(" %d",i);
        puts("");
        return;
    }
    if(count<want)return;
    // The first remaining member of a target subset is chosen in this order.
    // Each of its still live secants has disjoint endpoints.
    sort(eligible,eligible+count,[](Item a,Item b){return a.cost>b.cost;});
    for(int i=0;i<=count-want;i++){
        int id=eligible[i].id,d=eligible[i].cost;
        Mask edges[64];
        int j=0;
        for(Mask e:outside[id].pairs)if(!(e&deleted))edges[j++]=e;
        assert(j==d);
        // Even if both ends of every pending edge were removed for
        // the price of one, the suffix must still supply want-1 points.
        Mask optimistic=deleted;
        for(int k=0;k<d;k++)optimistic|=edges[k];
        Item next[343];
        int size=0;
        for(int k=i+1;k<count;k++){
            int cost=0;
            for(Mask e:outside[eligible[k].id].pairs)
                if(!(e&optimistic)&&++cost>left-d)break;
            if(cost<=left-d)next[size++]=eligible[k];
        }
        if(size<want-1)continue;
        auto choose=[&](auto &self,int pos,Mask m)->void{
            if(pos==d){
                search(m,left-d,want-1,next,size);
                return;
            }
            Mask e=edges[pos],bit=e&-e;
            self(self,pos+1,m|bit);
            self(self,pos+1,m|(e^bit));
        };
        choose(choose,0,deleted);
    }
}

int main(int argc,char**argv){
    if(argc!=3)return 1;
    budget=atoi(argv[1]);need=budget+atoi(argv[2]);
    int n,x,y,z;
    if(scanf("%d",&n)!=1||n<3||n>7)return 1;
    while(scanf("%d%d%d",&x,&y,&z)==3)seed.push_back({x,y,z});
    assert(seed.size()<128&&budget>=0&&budget<=int(seed.size())&&need>0);
    Item pool[343];
    for(int i=0;i<n*n*n;i++){
        Point p={i/n/n,i/n%n,i%n};
        if(find(seed.begin(),seed.end(),p)!=seed.end())continue;
        Candidate q{i,{}};
        Mask used=0;
        for(int a=0;a<int(seed.size());a++)for(int b=0;b<a;b++)
            if(collinear(p,seed[a],seed[b])){
                Mask e=(Mask(1)<<a)|(Mask(1)<<b);
                assert(!(e&used));used|=e;
                q.pairs.push_back(e);
            }
        if(int(q.pairs.size())<=budget){
            pool[outside.size()]={int(outside.size()),int(q.pairs.size())};
            outside.push_back(q);
        }
    }
    search(0,budget,need,pool,outside.size());
    printf("k %d need %d leaves %lld nodes",budget,need,leaves);
    for(int i=0;i<=budget;i++)printf(" %lld",nodes[i]);
    puts("");
}
