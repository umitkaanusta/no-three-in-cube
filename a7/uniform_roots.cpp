// Independent check of the uniform 84 root partition, without running the tree.
// Cells are visited in ascending order. For each selected pair forbid later
// cells on its primitive lattice ray. No other collinear point can follow it.
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <numeric>
#include <vector>
using namespace std;

using Board=uint64_t;
Board ray[49][49],rot[8][49];
vector<Board> firsts,seconds[128];

void generate(int start,int left,Board board,Board ban){
    if(!left){
        Board key=board,flip=0;
        for(int i=1;i<8;i++){
            Board b=0;
            for(Board s=board;s;s&=s-1)b|=rot[i][__builtin_ctzll(s)];
            if(i==4)flip=b;
            key=min(key,b);
        }
        if(key==board)firsts.push_back(board);
        if(board<=flip)seconds[(board>>21)&127].push_back(key);
        return;
    }
    for(int i=start;i<49;i++){
        if(2*(7-i/7)<left)break;
        Board bit=1ULL<<i;
        if(bit&ban)continue;
        Board next=ban;
        for(Board s=board;s;s&=s-1)next|=ray[__builtin_ctzll(s)][i];
        generate(i+1,left-1,board|bit,next);
    }
}

int main(){
    for(int i=0;i<49;i++){
        int x=i/7,y=i%7;
        for(int j=0;j<i;j++){
            int u=x-j/7,v=y-j%7,g=gcd(u,v);
            u/=g;v/=g;
            for(int a=x+u,b=y+v;a<7&&0<=b&&b<7;a+=u,b+=v)
                ray[j][i]|=1ULL<<(7*a+b);
        }
        for(int k=0;k<8;k++){
            int a=k>=4?6-x:x,b=y;
            for(int r=0;r<k%4;r++){
                int t=a;a=b;b=6-t;
            }
            rot[k][i]=1ULL<<(7*a+b);
        }
    }
    generate(0,12,0,0);
    sort(firsts.begin(),firsts.end());
    for(auto &v:seconds)sort(v.begin(),v.end());
    array<long long,200> counts{};
    for(int i=0;i<int(firsts.size());i++){
        Board f=firsts[i];
        auto &v=seconds[(f>>21)&127];
        counts[i%200]+=v.end()-lower_bound(v.begin(),v.end(),f);
    }
    for(int i=0;i<200;i++)printf("%d %lld\n",i,counts[i]);
    fprintf(stderr,"%zu canonical, %lld roots\n",firsts.size(),
            accumulate(counts.begin(),counts.end(),0LL));
}
