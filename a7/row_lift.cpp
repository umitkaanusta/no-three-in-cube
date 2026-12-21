// Enumerate all coordinate-plane-legal arrangements with prescribed
// counts on all 3*N*N axis lines. Test oblique lines only at leaves.
// Input: k and k cell IDs for each job. Only their projections are used.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type"
#define main central_driver
#include "central.cpp"
#undef main
#pragma clang diagnostic pop
using Domains = array<vector<Mask>,3*N>;
struct Solver {
    int count[3][N][N]{};
    long long nodes=0,leaves=0,legal=0;
    bool print=false;
    long long limit=0;
    bool cut=false;
    // Board at fixed coordinate d=h uses local axes (d+1,d+2).
    void build(vector<Mask> &out, int *row,int *col,int r,Mask m,Mask free) {
        if(r==N) {
            out.push_back(m);
            return;
        }
        Mask required=0;
        for(int j=0;j<N;j++) {
            if(!col[j]) free&=~colm[j];
            else if(col[j]==N-r) required|=bit(r*N+j);
        }
        Mask avail=free&rowm[r];
        if(required&~avail || pop(required)>row[r] || pop(avail)<row[r]) return;
        free&=~rowm[r];
        for(Mask t=avail;;t=(t-1)&avail) {
            if(pop(t)==row[r] && !(required&~t)) {
                Mask next=free;
                EACH(i,t) {
                    col[i%N]--;
                    EACH(j,m) next&=~line[i][j];
                }
                build(out,row,col,r+1,m|t,next);
                EACH(i,t) col[i%N]++;
            }
            if(!t) break;
        }
    }
    // Only yz counts can be hidden. The other margin fixes the
    // plane size, so enumerate every compatible completion of this one.
    void margins(vector<Mask>& out,int *row,int *col,int *unknown,int i,int left){
        if(left<0 || left>2*(N-i))return;
        if(i==N){build(out,row,col,0,0,ALL);return;}
        if(unknown[i]>=0){
            margins(out,row,col,unknown,i+1,left-unknown[i]);
        }else{
            for(int v=0;v<=2;v++){
                unknown[i]=v;
                margins(out,row,col,unknown,i+1,left-v);
            }
            unknown[i]=-1;
        }
    }
    void solve(Domains lists) {
        if(limit && nodes>=limit){cut=true;return;}
        nodes++;
        for(;;) {
            bool changed=false;
            // For every intersection line require the very same cell
            // mask in the two planes containing it, including all zeros.
            Mask seen[3*N][N][2][2]{};
            for(int a=0;a<3*N;a++) {
                if(lists[a].empty()) return;
                for(auto m:lists[a]) {
                    Mask c=0;
                    for(int i=0;i<N;i++) {
                        int b=(m>>(N*i))&FULL;
                        seen[a][i][0][b/64]|=bit(b%64);
                        EACH(j,b) c|=bit(j*N+i);
                    }
                    for(int i=0;i<N;i++) {
                        int b=(c>>(N*i))&FULL;
                        seen[a][i][1][b/64]|=bit(b%64);
                    }
                }
            }
            for(int a=0;a<3*N;a++) {
                int d=a/N,h=a%N;
                auto &v=lists[a];
                auto bad=[&](Mask m) {
                    Mask c=0;
                    for(int i=0;i<N;i++) {
                        int b=(m>>(N*i))&FULL;
                        if(!(seen[((d+1)%3)*N+i][h][1][b/64]&bit(b%64)))return true;
                        EACH(j,b) c|=bit(j*N+i);
                    }
                    for(int i=0;i<N;i++) {
                        int b=(c>>(N*i))&FULL;
                        if(!(seen[((d+2)%3)*N+i][h][0][b/64]&bit(b%64)))return true;
                    }
                    return false;
                };
                auto end=remove_if(v.begin(),v.end(),bad);
                if(end==v.begin())return;
                changed|=end!=v.end();
                v.erase(end,v.end());
            }
            if(!changed)break;
        }
        int pick=-1;
        for(int i=0;i<3*N;i++)
            if(lists[i].size()>1 && (pick<0 || lists[i].size()<lists[pick].size()))pick=i;
        if(pick>=0) {
            vector<Mask> choices;
            choices.swap(lists[pick]);
            for(auto m:choices) {
                lists[pick].assign(1,m);
                solve(lists);
                if(cut)return;
            }
            return;
        }
        leaves++;
        Stack s{};
        for(int h=0;h<N;h++)s[h]=lists[h][0];
        for(int h=0;h<N;h++)if(s[h]&forbidden(s,FULL,h))return;
        verify(s);
        legal++;
        if(print) {
            printf("SET");
            for(int h=0;h<N;h++)EACH(i,s[h]) printf(" %d%d%d",h,int(i/N),int(i%N));
            puts("");
        }
    }
    void run(int k,Mask known=ALL) {
        Domains lists;
        for(int i=0;i<k;i++) {
            int id;
            if(scanf("%d",&id)!=1 || id<0 || id>=N*N*N) abort();
            int p[3]={id/(N*N),id/N%N,id%N};
            for(int d=0;d<3;d++) if(++count[d][p[d]][p[(d+1)%3]]>2)abort();
        }
        EACH(i,ALL&~known)count[1][i/N][i%N]=-1;
        for(int d=0;d<3;d++) for(int h=0;h<N;h++) {
            int c[N];
            for(int i=0;i<N;i++)c[i]=count[(d+2)%3][i][h];
            int *r=count[d][h];
            if(known==ALL||d==0)build(lists[d*N+h],r,c,0,0,ALL);
            else if(d==1)margins(lists[d*N+h],r,c,r,0,accumulate(c,c+N,0));
            else margins(lists[d*N+h],r,c,c,0,accumulate(r,r+N,0));
        }
        solve(std::move(lists));
    }
};
int main(int argc,char**argv) {
    setup();
    int k;
    while(scanf("%d",&k)==1) {
        Solver s;
        if(argc>=3 && string(argv[1])=="partial"){
            unsigned long long known;
            if(scanf("%llu",&known)!=1)abort();
            s.limit=atoll(argv[2]);s.print=argc>3;
            s.run(k,known);
            printf("END %d %lld %lld %lld\n",s.cut,s.nodes,s.leaves,s.legal);
            fflush(stdout);
            continue;
        }
        s.print=argc>1;
        s.run(k);
        printf("END %lld %lld %lld\n",s.nodes,s.leaves,s.legal);
        fflush(stdout);
    }
}
