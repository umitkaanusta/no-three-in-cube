// Count marked 9-point seeds in 3x3x3 boxes. Input is a sequence of
// forbidden triple lists, grouped by equality of local collinearities.
#include <cstdio>
#include <chrono>
#include <cstdlib>
int ban[27][27],witness;
long long calls;
long long visit(int avail,int selected,int need){
    calls++;
    if(!need){witness=selected;return 1;}
    long long sum=0;
    while(__builtin_popcount(avail)>=need){
        int i=__builtin_ctz(avail);
        avail&=avail-1;
        int next=avail;
        for(int v=selected;v;v&=v-1)next&=~ban[i][__builtin_ctz(v)];
        sum+=visit(next,selected|(1<<i),need-1);
    }
    return sum;
}
int main(){
    int n;
    while(scanf("%d",&n)==1){
        for(auto &row:ban)for(int &m:row)m=0;
        for(int j=0;j<n;j++){
            int a,b,c;
            if(scanf("%d%d%d",&a,&b,&c)!=3)abort();
            if(!(a<b&&b<c))abort();
            ban[b][a]|=1<<c;
        }
        calls=0;
        auto start=std::chrono::steady_clock::now();
        auto count=visit((1<<27)-1,0,9);
        printf("%lld %lld %d %.5f\n",count,calls,witness,std::chrono::duration<double>(std::chrono::steady_clock::now()-start).count());
    }
}
