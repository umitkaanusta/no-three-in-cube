// Compare the original full-board test to pruning while the middle board
// has 1 or 2 rows left. See HANDOFF.md for commands and limits.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type"
#define main central_driver
#include "central.cpp"
#undef main
#pragma clang diagnostic pop

namespace early {
struct Stats {
    long long nodes=0, early=0, cheap=0, matched=0, unknown=0, leaves=0, passed=0;
};
struct Pattern {
    unsigned char r[N]{};
};
struct List {
    int top=0;
    vector<Pattern> v;
    bool seen[N][1<<N]{};
    void index() {
        for(auto &a:seen) fill(a,a+(1<<N),false);
        for(auto &p:v) for(int i=0;i<N;i++) seen[i][p.r[i]]=true;
    }
};

// Both transverse families encode each x-line as a complete bit mask.
// Stop with 'unknown' on large lists. Never use a truncated list to prune.
int match(const Stack &fixed,const Stack &possible,int goal,int K,bool masks) {
    List lists[2][N];
    for(int axis=0;axis<2;axis++) {
        Stack must{},avail{};
        for(int x=0;x<N;x++) {
            EACH(i,possible[x]) {
                int j=axis?i%N:i/N, k=axis?i/N:i%N;
                avail[j]|=bit(k*N+x);
                if(fixed[x]&bit(i)) must[j]|=bit(k*N+x);
            }
        }
        int sum=0;
        for(int j=0;j<N;j++) {
            Mask m=must[j];
            avail[j]&=~m;
            EACH(p,m) EACH(q,m&(bit(p)-1)) avail[j]&=~line[p][q];
            int floor=max(0,goal-sum-(N-j-1)*K);
            int t=capacity(m,avail[j],K,floor);
            if(t<floor) return 0;
            lists[axis][j].top=t;
            sum+=t;
        }
        if(!masks) continue;
        for(int j=0;j<N;j++) {
            auto &l=lists[axis][j];
            auto add=[&](Mask b) {
                Pattern p;
                for(int k=0;k<N;k++) p.r[k]=(b>>(k*N))&FULL;
                l.v.push_back(p);
                return l.v.size()>1024;
            };
            int lo=max(pop(must[j]),l.top-(sum-goal));
            for(int v=l.top;v>=lo;v--)
                if(fill_rows(avail[j],must[j],FULL,2*N-v,add)) return -1;
            if(l.v.empty()) return 0;
            l.index();
        }
    }
    if(!masks) return 1;
    bool changed=true;
    while(changed) {
        changed=false;
        for(int a=0;a<2;a++) for(int j=0;j<N;j++) {
            auto &l=lists[a][j];
            auto end=remove_if(l.v.begin(),l.v.end(),[&](const Pattern &p){
                for(int k=0;k<N;k++) if(!lists[1-a][k].seen[j][p.r[k]]) return true;
                return false;
            });
            if(end==l.v.begin()) return 0;
            if(end!=l.v.end()) {
                l.v.erase(end,l.v.end());
                l.index();
                changed=true;
            }
        }
    }
    return 1;
}

// Number of nonempty lines plus number with a second available position.
int bound(Mask m,bool byRow) {
    Mask any=0,two=0;
    for(int i=0;i<N;i++) {
        Mask stripe=byRow?(m>>i)&colm[0]:(m>>(N*i))&FULL;
        two|=any&stripe;
        any|=stripe;
    }
    return pop(any)+pop(two);
}

struct Search {
    Profile P;
    Stack s,base{};
    Stack loss[CELLS]{};
    int h,sel,open,need,mode,depth;
    // Optional cheaper test with more rows left (0 = off, the default).
    // Each transverse plane is capped by its x lines and by its in-plane
    // lines, at most two points each; the caps must reach the goal.
    int lineDepth=0;
    long long lineCuts=0;
    bool lines(Mask m,Mask free) {
        Stack avail=base;
        EACH(x,open) {
            Mask b=avail[x];
            EACH(i,m) b&=~loss[i][x];
            avail[x]=b;
        }
        avail[h]=m|free;
        Mask any=0,two=0;
        for(auto b:avail){two|=b&any;any|=b;}
        for(int d=0;d<2;d++) {
            int sum=0;
            for(int j=0;j<N;j++) {
                Mask strip=d?colm[j]:rowm[j];
                int across=pop(any&strip)+pop(two&strip),within=0;
                for(int x=0;x<N;x++) within+=min(2,pop(avail[x]&strip));
                sum+=min({P.K,across,within});
            }
            if(sum<P.goal){lineCuts++;return false;}
        }
        return true;
    }
    Stats &count;
    vector<Mask> kept;
    Mask witness=0;
    const Stack *truth=nullptr;
    Search(Profile p,Stack anchors,int middle,int method,int remaining,Stats &c):
        P(p),s(anchors),h(middle),sel(7<<(h-1)),open(FULL^sel),
        need(P.goal-pop(s[h-1])-pop(s[h+1])-P.size[h]),mode(method),depth(remaining),count(c) {}
    void accept(Mask m) {
        count.leaves++;
        s[h]=m;
        Mask ban[N];int cap[N];
        if(test(s,sel,P,ban,cap)==3) {
            count.passed++;
            kept.push_back(m);
        }
        s[h]=0;
    }
    bool check(Mask m,Mask free) {
        count.early++;
        Stack avail=base;
        int total=0;
        EACH(x,open) {
            Mask b=avail[x];
            EACH(i,m) b&=~loss[i][x];
            avail[x]=b;
            total+=min({P.K,bound(b,true),bound(b,false)});
        }
        if(total<need) {count.cheap++;return false;}
        // A common x-line can supply at most two cells, regardless of
        // which endpoint each perpendicular board wants to keep.
        Stack fixed=s;
        fixed[h]=m;
        avail[h]=m|free;
        Mask any=0,two=0;
        for(auto b:avail){two|=b&any;any|=b;}
        for(int d=0;d<2;d++) {
            int sum=0;
            for(int i=0;i<N;i++) {
                Mask strip=d?colm[i]:rowm[i];
                sum+=min(P.K,pop(any&strip)+pop(two&strip));
            }
            if(sum<P.goal){count.cheap++;return false;}
        }
        if(mode>=2) {
            int result=match(fixed,avail,P.goal,P.K,mode==3);
            if(truth) {
                for(int x=0;x<N;x++) if((*truth)[x]&~avail[x]) abort();
                // Also exercise full row agreement when unrestricted lists
                // overflow. Leave one extra plane variable in this control.
                Stack restricted=avail;
                int left=1;
                EACH(x,open) if(left--<=0) fixed[x]=restricted[x]=(*truth)[x];
                if(match(fixed,restricted,P.goal,P.K,true)!=1) abort();
            }
            if(result<0) count.unknown++;
            if(!result){count.matched++;return false;}
        }
        return true;
    }
    void dfs(Mask free,Mask board,int rows,int deficit) {
        count.nodes++;
        if(!rows) {
            if(!deficit) accept(board);
            return;
        }
        int best=N+1,r=-1,cost=0;
        EACH(i,rows) {
            int n=pop(free&rowm[i]);
            if(n<best) best=n,r=i;
            cost+=max(0,2-n);
        }
        if(cost>deficit) return;
        if(lineDepth && pop(rows)==lineDepth && !lines(board,free)) return;
        if(mode && pop(rows)==depth && !check(board,free)) return;
        int rest=rows^(1<<r);
        Mask choices=free&rowm[r];
        free&=~rowm[r];
        if(deficit>=2) dfs(free,board,rest,deficit-2);
        while(choices) {
            int i=first(choices);
            choices&=choices-1;
            Mask next=free;
            EACH(k,board) next&=~line[i][k];
            if(deficit) dfs(next,board|bit(i),rest,deficit-1);
            EACH(j,choices) {
                Mask cells=next;
                EACH(k,board) cells&=~line[j][k];
                dfs(cells,board|bit(i)|bit(j),rest,deficit);
            }
        }
    }
    void run() {
        int pair=sel^(1<<h);
        Mask ban=forbidden(s,pair,h);
        if(mode) {
            base=s;
            EACH(x,open) {
                base[x]=ALL&~forbidden(s,pair,x);
                EACH(i,ALL&~ban) EACH(a,pair) EACH(j,s[a]) loss[i][x]|=proj[h][a][x][i][j];
            }
        }
        if(depth<0) return; // Pair groups reuse the tables with a shared traversal.
        if(witness) {
            if(witness&ban) abort();
            // Follow the actual witness at the same row order as dfs.
            Mask free=ALL&~ban,m=0;
            int rows=FULL;
            while(rows) {
                int r=-1,best=N+1;
                EACH(i,rows) if(pop(free&rowm[i])<best) best=pop(free&rowm[i]),r=i;
                if(pop(rows)==depth && !check(m,free)) abort();
                Mask add=rowm[r]&witness;
                if(add&~free) abort();
                free&=~rowm[r];
                EACH(i,add) EACH(j,m) free&=~line[i][j];
                m|=add;
                rows^=1<<r;
            }
            accept(m);
            if(kept.size()!=1) abort();
        } else if(!mode) {
            enumerate(ban,P.size[h],[&](Mask m){accept(m);return false;});
        } else dfs(ALL&~ban,0,FULL,2*N-P.size[h]);
    }
};

void controls() {
    int k,n=0;
    Stats c;
    while(scanf("%d",&k)==1) {
        Stack cube[3]{};
        for(int i=0;i<k;i++) {
            int p[3];
            if(scanf("%d%d%d",p,p+1,p+2)!=3) abort();
            for(int d=0;d<3;d++) cube[d][p[d]]|=bit(N*p[(d+1)%3]+p[(d+2)%3]);
        }
        if(verify(cube[0])!=k) abort();
        int K=0;
        for(auto &axis:cube) for(auto m:axis) K=max(K,pop(m));
        for(auto &axis:cube) for(int h=1;h<N-1;h++) if(axis[h]) {
            Stack s{};
            s[h-1]=axis[h-1];s[h+1]=axis[h+1];
            auto P=make(k,K,h-1,h,h+1,pop(s[h-1]),pop(axis[h]),pop(s[h+1]));
            for(int depth:{1,2}) {
                Search t(P,s,h,3,depth,c);
                t.truth=&axis;
                t.witness=axis[h];
                t.run();
                n++;
            }
        }
    }
    printf("CONTROL %d passed, %lld list cutoffs\n",n,c.unknown);
    if(!n) abort();
}
}
#ifndef EARLY_ROWS_LIBRARY
int main(int argc,char **argv) {
    using namespace early;
    setup();
    if(argc==2 && string(argv[1])=="control"){controls();return 0;}
    if(argc!=5 || N!=7) return 2;
    int h=atoi(argv[1])+1, pairs=atoi(argv[2]),depth=atoi(argv[3]);
    if(h<1 || h>3 || pairs<1 || depth<1 || depth>2) return 2;
    mt19937_64 rng(atoi(argv[4]));
    auto pool=catalogue(11);
    auto P=make(75,11,h-1,h,h+1,11,11,11);
    vector<Stack> input(pairs);
    for(auto &s:input) for(int x:{h-1,h+1}) s[x]=pool[rng()%pool.size()];
    vector<vector<Mask>> ref(pairs);
    for(int mode=0;mode<=3;mode++) {
        Stats c;
        long long verified=0, calls=0;
        double audit=0;
        auto start=chrono::steady_clock::now();
        for(int i=0;i<pairs;i++) {
            Search t(P,input[i],h,mode,depth,c);
            t.run();
            if(!mode) ref[i]=std::move(t.kept);
            else if(mode==1 && ref[i]!=t.kept) abort();
            else if(mode>=2) {
                auto a=chrono::steady_clock::now();
                // Check every additional rejection by independent completion.
                auto s=input[i];
                size_t j=0;
                for(auto m:ref[i]) {
                    if(j<t.kept.size() && t.kept[j]==m){j++;continue;}
                    verified++;
                    s[h]=m;

                    auto found=[](const Stack &){abort();};
                    complete(s,t.sel,P,calls,found);
                }
                if(j!=t.kept.size()) abort();
                audit+=chrono::duration<double>(chrono::steady_clock::now()-a).count();
            }
        }
        printf("SAMPLE mode %d nodes %lld prefixes %lld cheap %lld match %lld unknown %lld middles %lld pass %lld %.3fs verified %lld calls %lld %.3fs\n",
               mode,c.nodes,c.early,c.cheap,c.matched,c.unknown,c.leaves,c.passed,
               chrono::duration<double>(chrono::steady_clock::now()-start).count()-audit,verified,calls,audit);
        fflush(stdout);
    }
}
#endif
