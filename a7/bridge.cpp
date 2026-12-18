// Fix margins for planes 1 and 3. Only the size of plane 2 is fixed.
// The stride samples outer pairs for timing. Only stride 1 is exhaustive.
#define VIEWS_LIBRARY
#include "two_views.cpp"
int main(int argc,char**argv){
    if(argc!=4)return 1;
    int stride=atoi(argv[1]),workers=atoi(argv[2]),k=atoi(argv[3]);
    if(stride<1||workers<1||k<1||k>2*N)return 1;
    setup();
    constexpr int L=N==3?0:1, M=L+1, R=L+2;
    int goal;
    while(scanf("%d",&goal)==1){
        Search t;
        for(int i=0;i<goal;i++){
            int id;
            if(scanf("%d",&id)!=1||id<0||id>=N*CELLS)abort();
            t.row[id/CELLS][id/N%N]++;
            t.col[id/CELLS][id%N]++;
        }
        vector<Mask> a,b;
        for(int h:{L,R}){
            if(accumulate(t.row[h],t.row[h]+N,0)>k)abort();
            t.generate(h==L?a:b,h,0,0,ALL);
        }
        int size=accumulate(t.row[M],t.row[M]+N,0);
        if(size>k)abort();
        Profile P{goal,k,{}};
        fill(P.size,P.size+N,-1);
        auto start=chrono::steady_clock::now();
        atomic<long long> cursor{0},triples{0},nodes{0},hits{0};
        vector<thread> pool;
        for(int j=0;j<workers;j++)pool.emplace_back([&]{
            long long count=0,visited=0;
            Stack s{};
            auto found=[&](const Stack& sol){
                hits++;
                string msg="SET";
                for(int h=0;h<N;h++)EACH(i,sol[h])
                    msg+=" "+to_string(h)+to_string(i/N)+to_string(i%N);
                puts(msg.c_str());
            };
            while(true){
                size_t i=cursor.fetch_add(stride);
                if(i>=a.size()*b.size())break;
                s[L]=a[i/b.size()];s[R]=b[i%b.size()];
                enumerate(forbidden(s,(1<<L)|(1<<R),M),size,[&](Mask m){
                    count++;
                    s[M]=m;
                    complete(s,7<<L,P,visited,found);
                    return false;
                });
            }
            triples+=count;nodes+=visited;
        });
        for(auto &w:pool)w.join();
        printf("%s %zu %zu %lld %lld %lld %.3f\n",stride==1?"DONE":"PILOT",
            a.size(),b.size(),triples.load(),nodes.load(),hits.load(),
            chrono::duration<double>(chrono::steady_clock::now()-start).count());
        fflush(stdout);
    }
}
