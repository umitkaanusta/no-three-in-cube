// F on x=0, B on y=0, C on y=1. F's y=0,1 rows each have one
// point. Count triples for which *no* pair of outside points of F,B
// can project to any cell of C outside x=0. All C with the right
// shared row then work. This is a sufficient subfamily only.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type"
#define main central_driver
#include "central.cpp"
#undef main
#pragma clang diagnostic pop

int main(int argc,char**argv){
    if(argc!=2)return 1;
    int k=atoi(argv[1]);
    if(k<2||k>2*N)return 1;
    setup();
    auto start=chrono::steady_clock::now();
    long long total=0,counts[N]{};
    vector<Mask> side[N],front[N][N];
    auto take=[&](Mask m){
        total++;
        if(pop(m&rowm[0])==1){
            int i=first(m&rowm[0]);
            side[i].push_back(m);
            counts[i]++;
            if(pop(m&rowm[1])==1)front[i][first(m&rowm[1])-N].push_back(m);
        }
        return false;
    };
    enumerate(0,k,take);
    Mask ban[CELLS]{};
    for(int x=1;x<N;x++)for(int z=0;z<N;z++)
        for(int t=2;t<N;t++)for(int q=0;q<N;q++){
            // In the y stack, B is at 0, F at t with local cell (0,q).
            bool hit=proj[0][t][1][x*N+z][q]!=0;
            if(hit!=(x%t==0 && (z-q)%t==0))abort();
            if(hit)ban[N*x+z]|=bit(N*t+q);
        }
    long long pairs=0,raw=0,good=0,tests=0;
    for(int i=0;i<N;i++){
        vector<Mask> masks;
        for(Mask b:side[i]){
            Mask m=0;
            EACH(p,b)m|=ban[p];
            masks.push_back(m);
        }
        sort(masks.begin(),masks.end());
        for(int j=0;j<N;j++){
            auto &boards=front[i][j];
            long long valid=0;
            for(size_t l=0,r;l<masks.size();l=r){
                for(r=l+1;r<masks.size() && masks[r]==masks[l];r++){}
                int count=0;
                for(Mask f:boards)count+=!(masks[l]&f);
                tests+=boards.size();
                valid+=count*(r-l);
            }
            raw+=counts[i]*counts[j]*boards.size();
            pairs+=valid;
            good+=valid*counts[j];
            printf("ROW %d %d %zu %lld %lld %lld\n",i,j,boards.size(),counts[i],counts[j],valid);
        }
    }
    printf("TOTAL %d %d %lld %lld %lld %lld %lld %.4f\n",N,k,total,tests,pairs,raw,good,
           chrono::duration<double>(chrono::steady_clock::now()-start).count());
}
