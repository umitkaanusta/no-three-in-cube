// Same boards and secants as slices.cpp. Store one bit per orbit and
// tabulate the largest legal subset of each mask by subset DP.
// Usage as slices. For case 4 at odd target, AXIS selects a fixed
// point by its distance from the nearer end of the axis (0..n/2).
// DENSE=1 enables adaptive size branching in case 4.
// SAMPLE and STRIDE are for timing only.
#define SLICES_LIBRARY
#include "slices.cpp"
#include <cmath>
using Bits = unsigned;
using Stack = array<Mask,13>;
struct alignas(16) Block {
    Bits lane[8]{};
    void merge(const Block &b) {
        for (int i=0;i<8;i++) lane[i] |= b.lane[i];
    }
};
Block conflict[256][269];
// For each chunk of seven orbit bits, cache the set of compatible
// board indices. Intersection leaves exactly the boards that fit.
struct Index {
    vector<Mask> words;
    int width;
    void init(const vector<Bits> &boards) {
        width=(boards.size()+63)/64;
        if (width<=1) return;
        words.resize(512*width);
        for(int k=0;k<4;k++)
            for(int b=0;b<128;b++)
                for(int i=0;i<int(boards.size());i++)
                    if(!(boards[i]&(Bits(b)<<(7*k))))
                        words[(128*k+b)*width+i/64]|=bit(i%64);
    }
    template<class F> void each(const vector<Bits> &boards, Bits ban,F take) const {
        if(width<=1) {
            for(Bits m:boards) if(!(m&ban)) take(m);
            return;
        }
        const Mask *p[4];
        for(int i=0;i<4;i++) p[i]=words.data()+(128*i+((ban>>(7*i))&127))*width;
        for(int j=0;j<width;j++) {
            Mask a=p[0][j]&p[1][j]&p[2][j]&p[3][j];
            EACH(i,a) take(boards[64*j+i]);
        }
    }
};
struct Layer {
    Index indexer[15];
    int base=0, len=0, top=0;
    Mask orbit[28]{};
    Bits id[49]{};
    vector<Bits> list[15];
    vector<unsigned char> dp;
    const unsigned char *best;
    Bits encode(Mask m) const {
        Bits r=0;
        EACH(i,m) r |= id[i];
        return r;
    }
    Mask decode(Bits m) const {
        Mask r=0;
        EACH(i,m) r |= orbit[i];
        return r;
    }
    int index(Bits ban) const {return (ban >> (base%32)) & ((1u<<len)-1);}
} layer[13];
bool spine(int c, int i) {
    auto p=place(c,i);
    return 2*p[0]==n-1 || p[1]==p[2];
}
void prepare(bool split=false) {
    int used[8]{};
    for(int c=0;c<slices;c++) {
        auto &l=layer[c];
        // The optional ordering makes the two-plane trace a high-bit prefix.
        for(int pass=0;pass<=(int)split;pass++)
        EACH(i,cells[c]) if (!l.id[i] && !(axis[c]&bit(i)) && (!split || spine(c,i)==pass)) {
            int j=local(image(place(c,i)));
            l.id[i]=l.id[j]=1u<<l.len;
            l.orbit[l.len++]=bit(i)|bit(j);
        }
        int k=0;
        while(k<8 && used[k]+l.len>32) k++;
        if(k==8) abort();
        l.base=32*k+used[k];
        used[k]+=l.len;
        for(int v=0;v<=14;v++) for(Mask m:boards[c][v]) if(!(m&axis[c])) {
            l.list[v].push_back(l.encode(m));
            l.top=v;
        }
        for(int v=0;v<=l.top;v++) l.indexer[v].init(l.list[v]);
        if(type!=4 && c) { l.best=layer[0].best; continue; }
        // Index by banned cells. A legal board is feasible for every
        // subset of its complement. Propagate to all such subsets.
        int full=(1<<l.len)-1;
        l.dp.resize(full+1);
        for(int v=0;v<=l.top;v++) for(auto m:l.list[v]) l.dp[full^m]=v;
        for(int b=1;b<=full;b*=2)
            for(int a=0;a<=full;a+=2*b)
                for(int i=a;i<a+b;i++) l.dp[i]=max(l.dp[i],l.dp[i+b]);
        l.best=l.dp.data();
    }
    for(int a=0;a<slices;a++) for(int b=0;b<slices;b++) if(a!=b)
        EACH(i,cells[a]) EACH(j,cells[b]) {
            if(!layer[a].id[i]) continue;
            auto &p=conflict[layer[a].base+low(layer[a].id[i])][layer[b].id[j] ? layer[b].base+low(layer[b].id[j]) : 256+b];
            for(int d=0;d<slices;d++) {
                auto &l=layer[d];
                p.lane[l.base/32] |= l.encode(hit[a][b][d][i][j])<<(l.base%32);
            }
        }
}
// Flip the first board within its slice, and reverse the stack.
// The two operations commute with the specified involution.
Stack transform(const Stack &s,int op) {
    Stack r{};
    for(int c=0;c<slices;c++) EACH(i,s[c]) {
        auto p=place(c,i);
        if(op&1) {
            p[0]=n-1-p[0];
            if(type==5) p[1]=n-1-p[1];
        }
        if(op&2) {
            p[2]=n-1-p[2];
            if(type==4) p[1]=n-1-p[1];
        }
        r[height(p)] |= bit(local(p));
    }
    return r;
}
Stack tests[4];
set<Stack> seen;
mutex solutions;
void emit(const Stack &s) {
    lock_guard<mutex> lock(solutions);
    for(int i=0;i<4;i++) {
        State t;
        t.s=transform(s,i);
        if(seen.insert(t.s).second) finish(t);
    }
}
struct Node {
    Block ban;
    int open,need;
    array<int,13> cap;
    Bits mask[13]{};
};
#ifndef BACKBONE_LIBRARY
double weight[29][29];
bool dense;
double score[13][25][8];
void dense_setup() {
    // Ordering only. Prefer dense boards and avoid large candidate lists.
    for(int c=0;c<slices;c++) {
        auto &l=layer[c];
        for(int k=0;k<=l.len;k++) {
            double f=double(l.len-k)/l.len, w=exp(0.08*l.len-0.15*k);
            for(int v=0;v<=l.top;v+=2) {
                score[c][k][v/2]=w*l.list[v].size();
                w*=f*exp(-1.1);
            }
        }
    }
}
struct Worker {
    Stack sol{};
    int fixed=0;
    long long count=0;
    void visit(Node t) {
        count++;
        if(!t.open) {
            if(!t.need) {
                Stack result=sol;
                for(int i=0;i<slices;i++)
                    if(t.mask[i]) result[i]=layer[i].decode(t.mask[i]);
                emit(result);
            }
            return;
        }
        int sum=0;
        Bits blocked[13];
        EACH(c,t.open) {
            auto &l=layer[c];
            auto m=blocked[c]=l.index(t.ban.lane[l.base/32]);
            sum+=t.cap[c]=min(t.cap[c],int(l.best[m]));
        }
        int slack=sum-t.need;
        if(slack<0) return;
        if(dense) {
            // Partition completions by the actual size of slice c.
            // Either fill it to its cap or reduce its cap by one pair.
            // The second branch leaves it open and may pick another slice.
            for(;;) {
                int c=-1;
                double best=1e100;
                EACH(a,t.open) if(t.cap[a]) {
                    double w=score[a][size(blocked[a])][t.cap[a]/2];
                    if(w<best) best=w,c=a;
                }
                if(c<0) c=low(t.open); // only empty boards remain
                expand(t,c,blocked[c],t.cap[c]);
                if(slack<2 || t.cap[c]==0) return;
                t.cap[c]-=2;
                slack-=2;
            }
        }
        // Estimate the number of branches from the density of free cells.
        // Only the order depends on this estimate.
        double best=1e100;
        int c=-1;
        EACH(d,t.open) {
            auto &l=layer[d];
            int v=max(0,t.cap[d]-slack);
            if(type==4) v+=(v&1);
            double f=double(l.len-size(blocked[d]))/max(1,l.len);
            double w=0;
            for(int j=v;j<=t.cap[d];j++) w+=l.list[j].size();
            for(int j=0;j<v;j+=2) w*=f;
            w*=weight[l.len][size(blocked[d])];
            if(w<best) best=w,c=d;
        }
        expand(t,c,blocked[c],max(0,t.cap[c]-slack));
    }
    void expand(Node &t,int c,Bits blocked,int minimum) {
        auto &l=layer[c];
        t.open^=1<<c;
        // Reuse the union of secants through each prospective orbit and
        // all previously selected orbits across siblings.
        Block add[28];
        Bits ready=0;
        for(int v=t.cap[c];v>=minimum;v--)
            l.indexer[v].each(l.list[v],blocked,[&](Bits m) {
                if(control && size(t.open)>=3) {
                    bool ok=false;
                    for(auto &s:tests) ok|=s[c]==l.decode(m);
                    if(!ok) return;
                }
                Node u=t;
                u.need-=v;
                u.mask[c]=m;

                if(t.open) {
                    EACH(i,m&~ready) {
                        auto row=conflict[l.base+i];
                        EACH(a,fixed) add[i].merge(row[256+a]);
                        for(int a=0;a<slices;a++) {
                            EACH(j,t.mask[a]) add[i].merge(row[layer[a].base+j]);
                        }
                    }
                    ready|=m;
                    EACH(i,m) u.ban.merge(add[i]);
                }
                visit(u);
            });
        t.open|=1<<c;
    }
};
struct Task { State t; int a; };
// Priority from the middle outwards. A maximum at the right end of
// its reflected pair can always be moved to the left by reversal.
int rankof(int c) { return -2*min(c,slices-1-c)+(2*c>=slices); }
bool restrict_size(State &s,int a,int v) {
    int sum=v;
    EACH(c,s.open) if(int(c)!=a) {
        if(type!=4) s.cap[c]=min(s.cap[c],v-(rankof(c)<rankof(a)));
        if(s.cap[c]<0) return false;
        sum+=s.cap[c];
    }
    return sum>=s.need;
}
int widest(const State &s) {
    int a=-1;
    EACH(c,s.open) if(a<0 || size(cells[c])>size(cells[a])) a=c;
    return a;
}
bool allowed(int a,Mask m) {
    if(!control) return true;
    for(auto &s:tests) if(s[a]==m) return true;
    return false;
}
int main(int argc,char **argv) {
    if(argc<4 || argc>7) return 2;
    n=atoi(argv[1]);type=atoi(argv[2]);target=atoi(argv[3]);
    int threads=argc>4?atoi(argv[4]):10;
    if(n<3 || n>7 || type<4 || type>5 || threads<1) return 2;
    show=argc>5;
    auto start=chrono::steady_clock::now();
    auto seconds=[&]{return chrono::duration<double>(chrono::steady_clock::now()-start).count();};
    setup();
    prepare();
    // Prefer planes on which many orbits have already been eliminated.
    for(int len=0;len<=28;len++)
        for(int blocked=0;blocked<=len;blocked++)
            weight[len][blocked]=exp(-0.1*len-0.6*blocked);
    if(argc==7) {
        read_control(argv[6]);
        for(int i=0;i<4;i++) tests[i]=transform(witness,i);
    }
    dense=type==4 && getenv("DENSE") && atoi(getenv("DENSE"))==1;
    if(dense) dense_setup();
    int distance=-1;
    if(const char *d=getenv("AXIS")) {
        if(type!=4 || !(target%2) || !(n%2) || d[0]<'0' ||
           d[0]>'0'+n/2 || d[1]) return 2;
        distance=d[0]-'0';
        printf("Axis distance %d\n",distance);
    }
    vector<Task> jobs;
    for(int x=0;x<(type==4?1<<slices:1);x++) {
        if(type==4 && (size(x)>2 || (target-size(x))%2)) continue;
        State t;
        t.need=target;t.open=(1<<slices)-1;
        int rev=0;
        bool ok=true;
        for(int c=0;c<slices;c++) {
            t.cap[c]=layer[c].top;
            if(x>>c&1) {
                rev|=1<<(slices-1-c);
                if(!axis[c] || !allowed(c,axis[c])) ok=false;
                put(t,c,axis[c]);
            }
        }
        if(!ok || x>rev) continue;
        // Exactly one singleton at odd target. Reversal swaps the ends.
        if(distance>=0 && x!=(1<<(2*distance))) continue;
        EACH(a,t.open) {
            if(type==4 ? int(a)!=widest(t) : 2*int(a)>=slices) continue;
            for(int v=0;v<=t.cap[a];v++) {
                State u=t;
                if(!restrict_size(u,a,v)) continue;
                for(auto m:layer[a].list[v]) {
                    Mask A=layer[a].decode(m);
                    if(!allowed(a,A)) continue;
                    State z=u;
                    put(z,a,A);
                    if(transform(z.s,1)[a]<A) continue;
                    jobs.push_back({z,int(a)});
                }
            }
        }
    }
    shuffle(jobs.begin(),jobs.end(),mt19937(1));
    size_t total=jobs.size();
    if(getenv("SAMPLE")) jobs.resize(min(total,size_t(atoi(getenv("SAMPLE")))));
    printf("%zu of %zu jobs, setup %.2fs\n",jobs.size(),total,seconds());fflush(stdout);
    const unsigned stride=getenv("STRIDE") ? atoi(getenv("STRIDE")) : 1;
    if(!stride) return 2;
    atomic<size_t> next{0},done{0};
    vector<thread> pool;
    for(int w=0;w<threads;w++) pool.emplace_back([&]{
        for(size_t i;(i=next++)<jobs.size();) {
            auto &t=jobs[i].t;
            Worker worker;
            // Random offset within the list of possible second boards.
            // Only for estimating time. STRIDE=1 visits every board.
            unsigned skip=stride==1 ? 0 : mt19937(i+777)()%stride;
            // In dense mode take a fullest remaining board within
            // three heights of the middle, breaking ties by index.
            // Include the widest open plane even for a degenerate band.
            int band=t.open;
            if(type==4) {
                band=1<<widest(t);
                if(dense) EACH(c,t.open)
                    if(abs(int(c)-(n-1))<=3) band|=1<<c;
            }
            EACH(b,band) {
                // Reversal fixes the middle first board pointwise in case 5.
                if(type==5 && 2*jobs[i].a==slices-1 && 2*int(b)>=slices) continue;
                for(int v=0;v<=t.cap[b];v++) {
                    State u=t;
                    if(dense) EACH(c,band) if(c!=b)
                        u.cap[c]=min(u.cap[c],v-2*(c<b));
                    if(!restrict_size(u,b,v)) continue;
                    for(auto m:layer[b].list[v]) {
                        if(skip) {skip--; continue;}
                        skip=stride-1;
                        Mask B=layer[b].decode(m);
                        if((B&t.ban[b]) || !allowed(b,B)) continue;
                        State z=u;
                        put(z,b,B);
                        Node r{};
                        r.open=z.open;r.cap=z.cap;r.need=z.need;
                        worker.sol=z.s;
                        worker.fixed=0;
                        for(int c=0;c<slices;c++) {
                            auto &l=layer[c];
                            if(z.s[c]&axis[c]) worker.fixed|=1<<c;
                            r.mask[c]=l.encode(z.s[c]);
                            r.ban.lane[l.base/32]|=l.encode(z.ban[c])<<(l.base%32);
                        }
                        // Fixed axis points have no ordinary orbit bit.
                        // Their secants with future boards are included in Worker.
                        worker.visit(r);
                    }
                }
            }
            nodes+=worker.count;
            auto d=++done;
            if(d%max(size_t(1),jobs.size()/100)==0) {
                lock_guard<mutex> guard(out);
                printf("%zu jobs %.2fs %lld nodes\n",d,seconds(),nodes.load());fflush(stdout);
            }
        }
    });
    for(auto &p:pool)p.join();
    printf("%s n %d type %d target %d: %lld sets, %lld nodes, %.2f s\n",
        control?"CONTROL":(getenv("SAMPLE") || stride>1)?"SAMPLE":distance>=0?"AXIS":"DONE",n,type,target,found.load(),nodes.load(),seconds());
}
#endif
