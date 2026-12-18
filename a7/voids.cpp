// Central consecutive triple. Enumerate outer boards avoiding specified
// stripes, reducing pairs by x reversal and y/z exchange when applicable.
#define EARLY_ROWS_LIBRARY
#include "early_rows.cpp"
namespace {
constexpr int h=N/2;
atomic<long long> lineCutTotal{0};
Mask swap_yz(Mask m){
    Mask b=0;
    EACH(i,m)b|=bit((i%N)*N+i/N);
    return b;
}
bool canonical(Mask a,Mask b){
    if(a>b)return false;
    Mask c=swap_yz(a),d=swap_yz(b);
    return make_pair(a,b)<=make_pair(min(c,d),max(c,d)); // lexicographic representative
}
void visit(Stack s,int goal,int cap,int mid,early::Stats &stats,long long &nodes,long long &hits){
    Profile p=make(goal,cap,h-1,h,h+1,pop(s[h-1]),mid,pop(s[h+1]));
    static const int depth=getenv("DEPTH")?atoi(getenv("DEPTH")):1;
    early::Search t(p,s,h,2,depth,stats);
    static const int lineDepth=getenv("LINES")?atoi(getenv("LINES")):0;
    static const bool keep=getenv("KEEP")!=nullptr;
    t.lineDepth=lineDepth;
    t.run();
    lineCutTotal+=t.lineCuts;
    if(keep) for(Mask m:t.kept) printf("KEEP %llu %llu %llu\n",
        (unsigned long long)s[h-1],(unsigned long long)m,(unsigned long long)s[h+1]);
    auto found=[&](const Stack& sol){
        hits++;
        string msg="SET";
        for(int x=0;x<N;x++) EACH(i,sol[x])
            msg+=" "+to_string(x)+to_string(i/N)+to_string(i%N);
        puts(msg.c_str());
    };
    for(Mask m:t.kept){
        s[h]=m;
        complete(s,7<<(h-1),p,nodes,found);
    }
}
}
int main(int argc,char**argv){
    setup();
    if(argc==2 && string(argv[1])=="control"){
        int goal,k;
        while(scanf("%d%d",&goal,&k)==2){
            Stack s{};
            for(int i=0;i<goal;i++){
                int id;
                if(scanf("%d",&id)!=1||id<0||id>=N*CELLS)abort();
                s[id/CELLS]|=bit(id%CELLS);
            }
            int mid=pop(s[h]);
            for(int x=0;x<N;x++)if(abs(x-h)!=1)s[x]=0;
            early::Stats stats;
            long long nodes=0,hits=0;
            visit(s,goal,k,mid,stats,nodes,hits);
            printf("END %lld %lld %lld\n",stats.nodes,nodes,hits);
        }
        return 0;
    }
    if((argc!=5 && argc!=6) || N!=7)return 1;
    int mid=argc==6?atoi(argv[5]):11;
    if(mid<9||mid>11)return 1;
    int y=atoi(argv[1]),z=atoi(argv[2]),stride=atoi(argv[3]),threads=atoi(argv[4]);
    if(y<0||y>=N||z<0||z>=N||stride<1||threads<1)return 1;
    auto start=chrono::steady_clock::now();
    vector<Mask> boards;
    enumerate(rowm[y]|colm[z],11,[&](Mask m){
        boards.push_back(m);return false;
    });
    long long b=boards.size(),sym=0;
    for(auto m:boards) sym+=m==swap_yz(m);
    long long expected=y==z?(b*b+2*b+sym*sym)/4:b*(b+1)/2;
    vector<thread> pool;
    atomic<int> cursor{0};
    atomic<long long> pairs{0},sampled{0},dfs{0},pass{0},completed{0},solutions{0};
    for(int t=0;t<threads;t++)pool.emplace_back([&]{
        early::Stats stats;
        long long nodes=0,hits=0,n=0,jobs=0;
        for(size_t i;(i=cursor++)<boards.size();){
            Stack s{};
            s[h-1]=boards[i];
            for(size_t j=0;j<boards.size();j++){
                if(y==z ? !canonical(boards[i],boards[j]) : boards[i]>boards[j])continue;
                n++;
                if((i*boards.size()+j)%stride)continue;
                jobs++;
                s[h+1]=boards[j];
                visit(s,75,11,mid,stats,nodes,hits);
            }
        }
        pairs+=n;sampled+=jobs;dfs+=stats.nodes;pass+=stats.passed;
        completed+=nodes;solutions+=hits;
    });
    for(auto &w:pool)w.join();
    if(pairs.load()!=expected || (stride==1 && sampled.load()!=expected))abort();
    printf("holes %d %d mid %d ",y,z,mid);
    printf("%s boards %zu pairs %lld sampled %lld dfs %lld passed %lld completion %lld hits %lld %.3fs\n",
        stride==1?"DONE":"PILOT",boards.size(),pairs.load(),sampled.load(),dfs.load(),
        pass.load(),completed.load(),solutions.load(),chrono::duration<double>(chrono::steady_clock::now()-start).count());
    if(getenv("LINES")) printf("line depth %s cuts %lld\n",getenv("LINES"),lineCutTotal.load());
}
