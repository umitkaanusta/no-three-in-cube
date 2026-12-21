// Batch consecutive outer boards from the sorted catalogue. The low bits
// of live identify the second outer boards still possible in this branch.
// Usage: pair_groups first_height blocks width seed   (sampling only)
#define EARLY_ROWS_LIBRARY
#include "early_rows.cpp"
namespace groups {
using early::Search;
using early::Stats;
struct Counts {
    Stats single;
    long long visits=0, shared=0, cut=0, saved=0, noLeaves=0, noPass=0;
};
struct Batch {
    Counts &c;
    vector<Search> lanes;
    Mask allowed[32]{}, support[CELLS]{}, chunks[4][256]{};
    Mask outside[CELLS][N]{};
    Stack base{};
    int width;
    Mask witness=0;
    Batch(Counts &stats,Profile P,int h,Mask a,const Mask *boards,int k):c(stats),width(k) {
        lanes.reserve(k);
        for(int i=0;i<k;i++) {
            Stack s{};
            s[h-1]=a;s[h+1]=boards[i];
            auto &t=lanes.emplace_back(P,s,h,2,-1,c.single);
            t.run(); // tables only
            t.depth=1;
            allowed[i]=ALL&~forbidden(s,t.sel^(1<<h),h);
            EACH(j,allowed[i]) support[j]|=bit(i);
            EACH(x,t.open) base[x]|=t.base[x];
        }
        for(int i=0;i<(k+7)/8;i++)
            for(int j=1;j<256;j++)
                chunks[i][j]=chunks[i][j&(j-1)]|allowed[8*i+first(j)];
        // A cell is forbidden for the whole batch if every lane allowing
        // this middle point forbids the cell. Narrower live subsets inherit it.
        EACH(p,ALL) if(support[p]) EACH(x,lanes[0].open) {
            Mask loss=ALL;
            EACH(i,support[p]) loss&=lanes[i].loss[p][x];
            outside[p][x]=loss;
        }
    }
    Mask possible(Mask live) const {
        Mask m=0;
        for(int i=0;live;i++,live>>=8) m|=chunks[i][live&255];
        return m;
    }
    bool room(Mask b) const {
        auto &t=lanes[0];
        int spare=pop(t.open)*t.P.K-t.need;
        EACH(x,t.open) {
            Mask m=base[x];
            EACH(i,b) m&=~outside[i][x];
            spare-=t.P.K-min({t.P.K,early::bound(m,true),early::bound(m,false)});
            if(spare<0) return false;
        }
        return true;
    }
    void dfs(Mask free,Mask board,int rows,int deficit,Mask live) {
        c.visits++;
        if(!live || (witness && !(live&1))) return;
        if(pop(live)==1 && !witness) {
            int i=first(live);
            lanes[i].dfs(free&allowed[i],board,rows,deficit);
            return;
        }
        c.shared++;
        free&=possible(live);
        int best=N+1,r=-1,cost=0;
        EACH(i,rows) {
            int n=pop(free&rowm[i]);
            if(n<best) best=n,r=i;
            cost+=max(0,2-n);
        }
        if(cost>deficit) return;
        if(pop(rows)==1) {
            if(!room(board)){c.cut++;c.saved+=pop(live);return;}
            EACH(i,live) lanes[i].dfs(free&allowed[i],board,rows,deficit);
            return;
        }
        Mask choices=free&rowm[r], required=witness&rowm[r];
        free&=~rowm[r];
        int rest=rows^(1<<r);
        if(deficit>=2 && !required) dfs(free,board,rest,deficit-2,live);
        while(choices) {
            int i=first(choices);
            choices&=choices-1;
            Mask next=free,l=live&support[i];
            EACH(p,board) next&=~line[p][i];
            if(deficit && (!witness || required==bit(i))) dfs(next,board|bit(i),rest,deficit-1,l);
            EACH(j,choices) {
                Mask pair=bit(i)|bit(j);
                if((witness && required!=pair) || !(l&support[j])) continue;
                Mask cells=next;
                EACH(p,board) cells&=~line[p][j];
                dfs(cells,board|pair,rest,deficit,l&support[j]);
            }
        }
    }
    void run() {
        auto before=c.single.leaves;
        auto passed=c.single.passed;
        auto &t=lanes[0];
        dfs(ALL,0,FULL,2*N-t.P.size[t.h],bit(width)-1);
        c.noLeaves+=before==c.single.leaves;
        c.noPass+=passed==c.single.passed;
    }
};

void control() {
    int k,n=0;
    Counts c;
    while(scanf("%d",&k)==1) {
        Stack cube[3]{};
        for(int i=0;i<k;i++) {
            int p[3];
            if(scanf("%d%d%d",p,p+1,p+2)!=3) abort();
            for(int d=0;d<3;d++) cube[d][p[d]]|=bit(N*p[(d+1)%3]+p[(d+2)%3]);
        }
        if(verify(cube[0])!=k) abort();
        int K=0;
        for(auto &s:cube) for(auto b:s) K=max(K,pop(b));
        for(auto &s:cube) for(int h=1;h<N-1;h++) if(s[h]) {
            auto P=make(k,K,h-1,h,h+1,pop(s[h-1]),pop(s[h]),pop(s[h+1]));
            Mask variants[8]{};
            for(int op=0;op<8;op++) EACH(p,s[h+1]) {
                int x=p/N,y=p%N;
                if(op&1) swap(x,y);
                if(op&2) x=N-1-x;
                if(op&4) y=N-1-y;
                variants[op]|=bit(x*N+y);
            }
            Batch b(c,P,h,s[h-1],variants,8);
            if(N==7) b.witness=s[h]; // follow its rows down to the last row
            b.run();
            auto &v=b.lanes[0].kept;
            if(find(v.begin(),v.end(),s[h])==v.end()) abort();
            if(N<7) for(auto &t:b.lanes) {
                Stats stats;
                Search ref(P,t.s,h,0,1,stats);
                ref.run();
                sort(ref.kept.begin(),ref.kept.end());
                sort(t.kept.begin(),t.kept.end());
                if(ref.kept!=t.kept) abort();
            }
            n++;
        }
    }
    if(!n) abort();
    printf("CONTROL %d placements passed\n",n);
}
}
int main(int argc,char **argv) {
    using namespace groups;
    setup();
    if(argc==2 && string(argv[1])=="control"){control();return 0;}
    if(argc!=5 || N!=7) return 2;
    int h=atoi(argv[1])+1,n=atoi(argv[2]),w=atoi(argv[3]);
    if(h<1 || h>3 || w<2 || w>32 || n<1) return 2;
    auto pool=catalogue(11);
    auto P=make(75,11,h-1,h,h+1,11,11,11);
    mt19937_64 rng(atoi(argv[4]));
    vector<pair<Mask,int>> jobs;
    // For one first board, group the entire other catalogue by its
    // effect on the middle. Equal bans still have distinct outside secants.
    Mask fixed=0;
    if(getenv("SIGNATURE")) {
        fixed=pool[rng()%pool.size()];
        auto start=chrono::steady_clock::now();
        Mask hit[CELLS]{};
        EACH(p,fixed) for(int j=0;j<CELLS;j++) hit[j]|=proj[h-1][h+1][h][p][j];
        vector<pair<Mask,Mask>> byBan;
        byBan.reserve(pool.size());
        for(auto b:pool) {
            Mask ban=0;
            EACH(j,b) ban|=hit[j];
            byBan.emplace_back(ban,b);
        }
        sort(byBan.begin(),byBan.end());
        int distinct=0;
        for(size_t i=0;i<pool.size();i++) {
            pool[i]=byBan[i].second;
            distinct+=!i || byBan[i].first!=byBan[i-1].first;
        }
        printf("A %llu masks %d sorted %.3fs\n",(unsigned long long)fixed,distinct,
               chrono::duration<double>(chrono::steady_clock::now()-start).count());
        fflush(stdout);
        if(getenv("CENSUS")) {
            start=chrono::steady_clock::now();
            long long rejected=0,checks=0,whole=0;
            // A subrange may use any square allowed by at least one board.
            // Failure on the union rules out every board in the subrange.
            auto split=[&](auto &self,int lo,int hi)->void {
                Mask ban=ALL;
                for(int j=lo;j<hi;j++) ban&=byBan[j].first;
                checks++;
                if(!enumerate(ban,11,[](Mask){return true;})) {
                    rejected+=hi-lo;
                    if(hi-lo>1) whole+=hi-lo;
                } else if(hi-lo>1 && byBan[lo].first!=byBan[hi-1].first) {
                    int mid=lo+(hi-lo)/2;
                    self(self,lo,mid);
                    self(self,mid,hi);
                }
            };
            for(int j=0;j<(int)pool.size();j+=w)
                split(split,j,min(j+w,(int)pool.size()));
            printf("FIXED A checks %lld noMiddle %lld inGroups %lld of %zu %.3fs\n",
                   checks,rejected,whole,pool.size(),
                   chrono::duration<double>(chrono::steady_clock::now()-start).count());
            fflush(stdout);
        }
    }
    for(int i=0;i<n;i++) {
        Mask a=fixed?fixed:pool[rng()%pool.size()];
        jobs.emplace_back(a,w*(rng()%(pool.size()/w)));
    }
    vector<vector<Mask>> ref(n*w);
    for(int mode=0;mode<=1;mode++) {
        Counts c;
        int j=0;
        auto start=chrono::steady_clock::now();
        for(auto [a,index]:jobs) {
            if(!mode) {
                for(int i=0;i<w;i++) {
                    Stack s{};
                    s[h-1]=a;s[h+1]=pool[index+i];
                    Search t(P,s,h,2,1,c.single);
                    t.run();
                    sort(t.kept.begin(),t.kept.end());
                    ref[j++]=std::move(t.kept);
                }
            } else {
                Batch b(c,P,h,a,&pool[index],w);
                b.run();
                for(auto &t:b.lanes) {
                    sort(t.kept.begin(),t.kept.end());
                    if(t.kept!=ref[j++]) abort();
                }
            }
        }
        auto &s=c.single;
        printf("SAMPLE %s blocks %d width %d nodes %lld shared %lld cut %lld lanes %lld noLeaves %lld noPass %lld middles %lld pass %lld %.4fs\n",
            mode?"group":"single",n,w,c.visits+s.nodes,c.shared,c.cut,c.saved,c.noLeaves,c.noPass,s.leaves,s.passed,
            chrono::duration<double>(chrono::steady_clock::now()-start).count());
        fflush(stdout);
    }
}
