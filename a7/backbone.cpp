// Case 4 only. Choose the entire y=z and x=(n-1)/2 planes, then
// enumerate the remainder by height y+z. CLI as in fast_slices.
// AXIS=0 restricts odd targets to the endpoint. STRIDE samples pairs
// of plane boards, not pairs of ordinary slices. MIN_PAIRS and MAX_PAIRS
// bound the total number of off-axis pairs in the two planes together.
// MIN_PEAK is a lower bound on the larger individual pair count.
// Set LEARN=1 to test and retain one-orbit conflicts among siblings.
#define BACKBONE_LIBRARY
#include "fast_slices.cpp"
#include <string>

struct Domain {
    vector<Bits> list[15];
    Index idx[15];
    vector<unsigned char> best;
    int top=0;
};
struct Section {
    int width=0;
    Bits outside=0;
    vector<Domain> byTrace;
} sections[13];

// All boards with exactly this intersection with the two special planes.
// Store just their remaining points. In particular, interactions in the
// same slice with the fixed trace are already checked by the catalogue.
void condition() {
    for(int c=0;c<slices;c++) {
        auto &s=sections[c];
        auto &l=layer[c];
        while(s.width<l.len && !spine(c,low(l.orbit[s.width]))) s.width++;
        s.outside=(1u<<s.width)-1;
        s.byTrace.resize(1u<<(l.len-s.width));
        for(int v=0;v<=l.top;v+=2) for(Bits m:l.list[v]) {
            Domain &d=s.byTrace[m>>s.width];
            Bits b=m&s.outside;
            int k=2*size(b);
            d.list[k].push_back(b);
            d.top=max(d.top,k);
        }
        for(auto &d:s.byTrace) if(!d.list[0].empty()) {
            d.best.resize(s.outside+1);
            for(int v=0;v<=d.top;v+=2) {
                d.idx[v].init(d.list[v]);
                for(Bits m:d.list[v]) d.best[s.outside^m]=v;
            }
            for(unsigned b=1;b<=s.outside;b*=2)
                for(unsigned a=0;a<=s.outside;a+=2*b)
                    for(unsigned i=a;i<a+b;i++) d.best[i]=max(d.best[i],d.best[i+b]);
        }
    }
}

using Trace=array<Bits,13>;
struct Plane {
    vector<Trace> choices;
    vector<pair<int,int>> orbits;
    vector<Point> points;
    void generate(int from,Trace &t) {
        choices.push_back(t);
        for(int k=from;k<int(orbits.size());k++) {
            auto [c,i]=orbits[k];
            int old=points.size();
            bool ok=true;
            EACH(j,layer[c].orbit[i]) {
                Point q=place(c,j);
                for(int a=0;a<int(points.size());a++)
                    for(int b=0;b<a;b++) if(flat(q,points[a],points[b])) ok=false;
                points.push_back(q);
            }
            if(ok) {
                t[c]|=1u<<i;
                generate(k+1,t);
                t[c]^=1u<<i;
            }
            points.resize(old);
        }
    }
    void build(int fixed,bool diagonal) {
        for(int c=0;c<slices;c++) {
            if(fixed>>c&1) {
                points.push_back(place(c,low(axis[c])));
                continue;
            }
            for(int i=sections[c].width;i<layer[c].len;i++) {
                auto p=place(c,low(layer[c].orbit[i]));
                if((p[1]==p[2])==diagonal) orbits.emplace_back(c,i);
            }
        }
        Trace t{};
        generate(0,t);
    }
};

double weight[29][29];
bool learn;
struct Worker {
    Domain *dom[13];
    int fixed;
    long long count=0,passed=0;
    void visit(const Node &t,bool mirror) {
        count++;
        if(!t.open) {
            if(t.need) return;
            Stack r{};
            for(int c=0;c<slices;c++)
                r[c]=(fixed>>c&1)?axis[c]:layer[c].decode(t.mask[c]);
            emit(r);
            return;
        }
        int slack=-t.need,cap[13];
        Bits ban[13];
        EACH(c,t.open) {
            auto &l=layer[c];
            ban[c]=l.index(t.ban.lane[l.base/32])&sections[c].outside;
            slack+=cap[c]=dom[c]->best[ban[c]];
        }
        if(slack<0) return;
        double best=1e100;
        int c=-1;
        EACH(a,t.open) {
            int v=max(0,cap[a]-slack),len=sections[a].width;
            int blocked=size(ban[a]);
            double w=0;
            for(int j=v;j<=cap[a];j+=2) w+=dom[a]->list[j].size();
            for(int j=0;j<v;j+=2) w*=double(len-blocked)/len;
            w*=weight[len][blocked];
            if(w<best) best=w,c=a;
        }
        Block add[28];
        Bits ready=0, rejected=0;
        auto &d=*dom[c];
        for(int v=cap[c];v>=max(0,cap[c]-slack);v-=2)
            d.idx[v].each(d.list[v],ban[c],[&](Bits m) {
                if(m&rejected) return;
                bool nextMirror=mirror;
                if(mirror && m) {
                    Stack r{};
                    r[c]=layer[c].decode(m);
                    auto f=transform(r,1)[c];
                    if(f<r[c]) return;
                    nextMirror=(f==r[c]);
                }
                Node u=t;
                u.mask[c]|=m;
                u.need-=v;
                u.open^=1<<c;
                if(control && size(u.open)>=3) {
                    bool ok=false;
                    for(auto &s:tests) ok|=s[c]==layer[c].decode(u.mask[c]);
                    if(!ok) return;
                }
                Bits unseen=m&~ready;
                EACH(i,unseen) {
                    auto row=conflict[layer[c].base+i];
                    EACH(a,fixed) add[i].merge(row[256+a]);
                    for(int a=0;a<slices;a++)
                        EACH(j,t.mask[a]) add[i].merge(row[layer[a].base+j]);
                }
                ready|=m;
                // A single orbit can already prevent all completions at
                // this node. Charge the entire slice its largest possible
                // size. If the other slices still fall short, remember
                // this one-orbit conflict for every sibling.
                if(learn && unseen && d.list[v].size()>12) {
                    EACH(i,unseen) {
                        int room=slack;
                        EACH(j,u.open) {
                            auto &l=layer[j];
                            Bits extra=l.index(add[i].lane[l.base/32])&sections[j].outside;
                            room-=cap[j]-dom[j]->best[ban[j]|extra];
                            if(room<0) { rejected|=1u<<i; break; }
                        }
                    }
                    if(m&rejected) return;
                }
                EACH(i,m) u.ban.merge(add[i]);
                visit(u,nextMirror);
            });
    }

    void start(const Trace &a,const Trace &b) {
        Node t{};
        t.need=target-size(fixed);
        int sum=0;
        for(int c=0;c<slices;c++) if(!(fixed>>c&1)) {
            auto &s=sections[c];
            Bits m=t.mask[c]=a[c]|b[c];
            t.need-=2*size(m);
            dom[c]=&s.byTrace[m>>s.width];
            if(dom[c]->best.empty()) return;
            if(dom[c]->top) t.open|=1<<c;
            sum+=dom[c]->top;
        }
        if(sum<t.need || t.need<0) return;
        // Include every secant of the selected planes. Two axis points
        // only hit the axis. A secant in one height stays in that height.
        for(int c=0;c<slices;c++) EACH(i,t.mask[c]) {
            auto row=conflict[layer[c].base+i];
            EACH(d,fixed) t.ban.merge(row[256+d]);
            for(int d=0;d<c;d++)
                EACH(j,t.mask[d]) t.ban.merge(row[layer[d].base+j]);
        }
        for(int c=0;c<slices;c++)
            if(t.mask[c]&layer[c].index(t.ban.lane[layer[c].base/32])) return;
        passed++;
        // Both selected planes are invariant under x reversal, so we
        // may orient the first residual board that breaks this symmetry.
        visit(t,true);
    }
};

int main(int argc,char **argv) {
    if(argc<4 || argc>7) return 2;
    n=atoi(argv[1]); type=atoi(argv[2]); target=atoi(argv[3]);
    int threads=argc>4?atoi(argv[4]):10;
    if(type!=4 || n<3 || n>7 || threads<1 || target<0) return 2;
    show=argc>5;
    int stride=getenv("STRIDE")?atoi(getenv("STRIDE")):1;
    if(stride<1 || (getenv("AXIS") && (string(getenv("AXIS"))!="0" || n%2==0 || target%2==0))) return 2;
    auto start=chrono::steady_clock::now();
    auto elapsed=[&]{return chrono::duration<double>(chrono::steady_clock::now()-start).count();};
    learn=getenv("LEARN")!=nullptr;
    setup();
    prepare(true);
    condition();
    for(int i=0;i<=28;i++) for(int j=0;j<=i;j++) weight[i][j]=exp(-0.1*i-0.6*j);
    if(argc==7) {
        read_control(argv[6]);
        for(int i=0;i<4;i++) tests[i]=transform(witness,i);
    }
    int lo=getenv("MIN_PAIRS")?atoi(getenv("MIN_PAIRS")):0;
    int hi=getenv("MAX_PAIRS")?atoi(getenv("MAX_PAIRS")):14;
    int peak=getenv("MIN_PEAK")?atoi(getenv("MIN_PEAK")):0;
    if(peak<0 || peak>7 || lo<0 || hi>14 || hi<lo) return 2;
    auto pairs=[](const Trace &t) {
        int sum=0;
        for(Bits m:t) sum+=size(m);
        return sum;
    };
    for(int x=0;x<(1<<slices);x++) {
        if(size(x)>2 || (target-size(x))%2 || (getenv("AXIS") && x!=1)) continue;
        int rev=0;
        bool ok=true;
        EACH(c,x) {
            if(!axis[c]) ok=false;
            rev|=1<<(slices-1-c);
        }
        if(!ok || x>rev) continue;
        Plane a,b;
        a.build(x,true); b.build(x,false);
        size_t total=a.choices.size()*b.choices.size();
        vector<size_t> jobs;
        mt19937 rng(43);
        vector<int> ac,bc;
        for(auto &t:a.choices) ac.push_back(pairs(t));
        for(auto &t:b.choices) bc.push_back(pairs(t));
        for(int k=0;k<=7;k++)
            printf("%d pairs: diagonal %zu, middle %zu\n",k,
                   size_t(count(ac.begin(),ac.end(),k)),size_t(count(bc.begin(),bc.end(),k)));
        size_t totals[15]{};
        for(size_t i=0;i<total;i++) {
            int k=ac[i/bc.size()]+bc[i%bc.size()];
            if(k>14) abort();
            totals[k]++;
            if(k<lo || k>hi || max(ac[i/bc.size()],bc[i%bc.size()])<peak) continue;
            if(control) {
                bool match=false;
                for(auto &s:tests) {
                    bool same=true;
                    for(int c=0;c<slices;c++) {
                        Bits m=a.choices[i/b.choices.size()][c]|b.choices[i%b.choices.size()][c];
                        same &= (layer[c].encode(s[c]) & ~sections[c].outside)==m;
                        same &= bool(x>>c&1)==bool(s[c]&axis[c]);
                    }
                    match|=same;
                }
                if(!match) continue;
            }
            jobs.push_back(i);
        }
        for(int j=0;j<=14;j++) if(totals[j])
            printf("%d plane pairs: %zu board combinations\n",j,totals[j]);
        shuffle(jobs.begin(),jobs.end(),rng);
        jobs.resize((jobs.size()+stride-1)/stride);
        atomic<long long> bySize[15]{};
        atomic<size_t> runs[15]{};
        printf("fixed %d, %zu diagonal x %zu middle, %zu jobs, %.2fs\n",
               x,a.choices.size(),b.choices.size(),jobs.size(),elapsed());
        fflush(stdout);
        atomic<size_t> next{0},done{0},passed{0};
        vector<thread> pool;
        for(int k=0;k<threads;k++) pool.emplace_back([&]{
            for(size_t i;(i=next++)<jobs.size();) {
                Worker w;
                w.fixed=x;
                size_t j=jobs[i];
                w.start(a.choices[j/b.choices.size()],b.choices[j%b.choices.size()]);
                int k=ac[j/bc.size()]+bc[j%bc.size()];
                bySize[k]+=w.count;
                runs[k]++;
                nodes+=w.count;
                passed+=w.passed;
                auto q=++done;
                if(q%max(size_t(100),jobs.size()/20)==0) {
                    lock_guard<mutex> guard(out);
                    printf("%zu jobs, %lld nodes, %.2fs\n",q,nodes.load(),elapsed());
                    fflush(stdout);
                }
            }
        });
        for(auto &p:pool) p.join();
        for(int j=0;j<=14;j++) if(runs[j])
            printf("pairs %d: %zu jobs, %lld nodes\n",j,runs[j].load(),bySize[j].load());
        printf("%zu pairs passed initial checks\n",passed.load());
    }
    printf("%s n %d type %d target %d: %lld sets, %lld nodes, %.2f s\n",
        control?"CONTROL":stride>1?"SAMPLE":lo || hi!=14 || peak?"RANGE":getenv("AXIS")?"AXIS":"DONE",n,type,target,
        found.load(),nodes.load(),elapsed());
}
