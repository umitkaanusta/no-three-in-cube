// Unrestricted pilot for the case where all coordinate planes hold <=11.
// Sample two 11-point boards with an 11-point board required halfway.
// Count pairs surviving successively stronger necessary conditions.
// Usage: support sample_count [seed]. Counts are samples, never exclusions.
#define main unused_planes_main
#include "planes.cpp"
#undef main
#include <chrono>
#include <random>

vector<Mask> eleven;
void collect11(Mask m, Mask free) {
    if (count_bits(m)==11) {
        eleven.push_back(m);
        return;
    }
    while (count_bits(m)+count_bits(free)>=11) {
        int i=first_bit(free);
        free &= free-1;
        Mask next=free;
        EACH(j,m) next &= ~line[j][i];
        collect11(m|bit(i),next);
    }
}

// In each perpendicular board the chosen parallel planes specify
// entire rows. Free cells exclude ALL secants between chosen planes,
// including every secant of the forced cells within this board.
int capacity(Mask fixed, Mask free, int ceiling, int floor) {
    auto accept=[](Mask){return true;};
    for(int v=ceiling;v>=max(floor,count_bits(fixed));v--)
        if(fill_rows(free,fixed,127,14-v,accept)) return v;
    return floor-1;
}

struct Trial {
    int a,b,c;
    int goal=75, ceiling=11;
    // For this progression, share the capacity across every board triple
    // with identical intersections with a given perpendicular plane.
    vector<unsigned char> cache=vector<unsigned char>(1<<21,255);
    int cached=0;
    int group(Mask fixed) {
        int key=((fixed>>(7*a))&127) | (((fixed>>(7*b))&127)<<7)
                | (((fixed>>(7*c))&127)<<14);
        auto &v=cache[key];
        if(v==255) {
            Mask free=all&~(row[a]|row[b]|row[c]);
            EACH(i,fixed) EACH(j,fixed& (bit(i)-1)) free &= ~line[i][j];
            v=capacity(fixed,free,ceiling,goal-6*ceiling);
            cached++;
        }
        return v;
    }
    // Return the number of tests passed including existence of a middle.
    int test(const Stack &s) {
        int budget=7*ceiling-goal;
        Stack fixed[2]{},free[2]{},open{};
        for(int i=0;i<7;i++) if(s[i]) {
            EACH(p,s[i]) {
                fixed[0][p/7]|=bit(i*7+p%7);
                fixed[1][p%7]|=bit(i*7+p/7);
            }
        }
        for(auto &axis:fixed) {
            int left=budget;
            for(Mask m:axis) {
                left-=ceiling-group(m);
                if(left<0) return 1;
            }
        }
        for(int i=0;i<7;i++) if(!s[i]) {
            open[i]=all & ~forbidden(s,i);
            EACH(p,open[i]) {
                free[0][p/7]|=bit(i*7+p%7);
                free[1][p%7]|=bit(i*7+p/7);
            }
        }
        for(int axis=0;axis<2;axis++) {
            int left=budget;
            for(int j=0;j<7;j++) {
                left-=ceiling-capacity(fixed[axis][j],free[axis][j],ceiling,ceiling-left);
                if(left<0) return 2;
            }
        }
        int left=budget;
        for(int i=0;i<7;i++) {
            if(s[i]) left-=ceiling-count_bits(s[i]);
            else left-=ceiling-capacity(0,open[i],ceiling,ceiling-left);
            if(left<0) return 3;
        }
        return 4;
    }
};

void controls() {
    // All nine progressions of a known legal 74 on all three axes.
    FILE *f=fopen("results/n7.txt","r");
    int n,p[3],k=0;
    if(!f || fscanf(f,"%d",&n)!=1 || n!=7) abort();
    Stack cube[3]{};
    while(fscanf(f,"%d%d%d",p,p+1,p+2)==3) {
        for(int i=0;i<3;i++)
            cube[i][p[i]] |= bit(7*p[(i+1)%3]+p[(i+2)%3]);
        k++;
    }
    fclose(f);
    if(k!=74) abort();
    int checks=0;
    for(int d=1;d<=3;d++) for(int i=0;i+2*d<7;i++) {
        Trial t{i,i+d,i+2*d,74,13};
        for(auto &q:cube) {
            Stack s{};
            for(int j:{t.a,t.b,t.c})s[j]=q[j];
            if((forbidden(s,t.b)&s[t.b]) || t.test(s)!=4) abort();
            checks++;
        }
    }
    printf("%d witness checks passed\n",checks);
}

int main(int argc,char **argv) {
    if(argc<2 || argc>3 || atoi(argv[1])<=0) return 2;
    int samples=atoi(argv[1]);
    mt19937 rng(argc>2?atoi(argv[2]):17);
    setup();
    controls();
    collect11(0,all);
    if(eleven.size()!=4399596) abort();
    uniform_int_distribution<int> pick(0,int(eleven.size())-1);
    vector<pair<Mask,Mask>> pairs;
    for(int r=0;r<samples;r++) pairs.push_back({eleven[pick(rng)],eleven[pick(rng)]});
    // Representatives under reversing the seven heights.
    for(int d=1;d<=3;d++)for(int i=0;i+d<=3;i++) {
        Trial t{i,i+d,i+2*d};
        long long byPair[5]{},byTriple[5]{};
        auto start=chrono::steady_clock::now();
        for(auto [A,C]:pairs) {
            Stack s{};
            s[t.a]=A;s[t.c]=C;
            int best=0;
            enumerate(forbidden(s,t.b),11,[&](Mask B){
                s[t.b]=B;
                int level=t.test(s);
                best=max(best,level);
                for(int j=1;j<=level;j++)byTriple[j]++;
                return false;
            });
            for(int j=0;j<=best;j++)byPair[j]++;
        }
        printf("%d%d%d pairs",t.a,t.b,t.c);
        for(auto x:byPair)printf(" %lld",x);
        printf(" triples");
        for(int j=1;j<=4;j++)printf(" %lld",byTriple[j]);
        printf(" groups %d %.3fs\n",t.cached,
               chrono::duration<double>(chrono::steady_clock::now()-start).count());
        fflush(stdout);
    }
}
