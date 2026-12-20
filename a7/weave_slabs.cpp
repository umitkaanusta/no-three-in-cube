// Enumerate bad slab projections of fixed total and number of twos.
// Take the lex greatest representative among row orderings by decreasing
// (sum,twos) and arbitrary column permutations. Equal-weight rows and
// equal-prefix columns can then each be required to decrease lexically.
#define WEAVE_SLABS
#include "box_neighbors.cpp"

long long nfound;
void trial(int d,int start,int h,int q,Row sums){
    nodes[d]++;
    if(d==7){
        if(h||q)return;
        nfound++;
        for(auto r:byrow){for(int x:r)printf("%d",x);printf(" ");}
        puts("");return;
    }
    for(int i=start;i<int(rows.size());i++){
        auto [v,a]=rows[i]; int s=v/10,k=v%10;
        if(s*(7-d)<h)break;
        if(s>h||k>q||h-s<2*(q-k))continue;
        Row t=sums;
        bool ok=true;
        for(int j=0;j<7;j++){
            t[j]+=a[j];
            if(t[j]>6||(j&&a[j]>a[j-1]&&bycol[j]==bycol[j-1])){ok=false;break;}
        }
        if(!ok)continue;
        byrow[d]=a;
        for(int j=0;j<7;j++)bycol[j][d]=a[j];
        if(check(d))trial(d+1,i,h-s,q-k,t);
        for(int j=0;j<7;j++)bycol[j][d]=0;
    }
}
int main(int argc,char**argv){
    if(argc!=3)return 1;
    auto start=chrono::steady_clock::now();
    threshold=-4;
    for(int i=0;i<2187;i++){
        Row r;int v=i,h=0,q=0;
        for(int &a:r){a=v%3;v/=3;h+=a;q+=a==2;}
        if(h<=6)rows.push_back({10*h+q,r});
    }
    sort(rows.begin(),rows.end(),[](auto&a,auto&b){
        return a.weight!=b.weight?a.weight>b.weight:a.a>b.a;
    });
    trial(0,0,atoi(argv[1]),atoi(argv[2]),{});
    for(auto n:nodes)fprintf(stderr,"%lld ",n);
    fprintf(stderr,"hits %lld seconds %.4f\n",nfound,chrono::duration<double>(chrono::steady_clock::now()-start).count());
}
