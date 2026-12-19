// Construct low-overlap examples in a RELAXATION. No three-in-line test.
// mode 0: no additional rules. mode 1: penalize overfull axis lines.
// Read the requested symmetry permutations on 343 sites.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <random>
using namespace std;
int perm[47][343],invp[47][343],occ[343],overlap[47],axes[343][3],counts[147],num,cap,mode;
int penalty(int x,int lim){return max(0,x-lim)*max(0,x-lim);}
int change(int p,int delta){
    int cost=0;
    for(int i=0;i<num;i++){
        int q=perm[i][p];
        int d=delta*(q==p?1:occ[q]+occ[invp[i][p]]);
        cost+=penalty(overlap[i]+d,cap)-penalty(overlap[i],cap);
        overlap[i]+=d;
    }
    if(mode)for(int j:axes[p]){
        cost+=penalty(counts[j]+delta,2)-penalty(counts[j],2);
        counts[j]+=delta;
    }
    occ[p]+=delta;
    return cost;
}
int main(int argc,char**argv){
    if(argc!=4)return 2;
    cap=atoi(argv[1]);mode=atoi(argv[2]);
    mt19937 gen(atoi(argv[3]));
    if(scanf("%d",&num)!=1||num<1||num>47)return 2;
    for(int i=0;i<num;i++)for(int p=0;p<343;p++){
        if(scanf("%d",&perm[i][p])!=1)return 2;
        invp[i][perm[i][p]]=p;
    }
    int ids[343];
    for(int p=0;p<343;p++){
        ids[p]=p;
        axes[p][0]=p%49; axes[p][1]=49+p/49*7+p%7; axes[p][2]=98+p/7;
    }
    int best=100000;
    for(int rep=0;rep<12;rep++){
        shuffle(ids,ids+343,gen);
        int e=0;
        for(int i=0;i<75;i++)e+=change(ids[i],1);
        for(int j=0;j<100000;j++){
            int a=gen()%75,b=75+gen()%268,p=ids[a],q=ids[b];
            int diff=change(p,-1);diff+=change(q,1);
            double t=2.0*exp(-4.0*j/100000);
            if(diff<=0||gen()/4294967296.<exp(-diff/t)){
                swap(ids[a],ids[b]);e+=diff;
            }else{change(q,-1);change(p,1);}
            best=min(best,e);
            if(!e){
                printf("%d",rep*100000+j+1);
                for(int i=0;i<75;i++)printf(" %d",ids[i]);
                puts("");return 0;
            }
        }
        for(int i=0;i<75;i++)change(ids[i],-1);
    }
    printf("miss %d\n",best);
}
