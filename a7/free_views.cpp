// Fix row and column sums only at the heights in the supplied bitmask.
// Remaining planes have no fixed margins. K caps every coordinate plane.
#define VIEWS_LIBRARY
#include "two_views.cpp"
struct FreeSearch : Search {
    Profile profile{};
    long long partial=0,expanded=0;
    Lists domains;
    void search(int fixed,int left) {
        if(limit && partial+expanded>=limit){cut=true;return;}
        partial++;
        if(!left){
            auto found=[&](const Stack &a){
                leaves++;
                printf("SET");
                for(int x=0;x<N;x++) EACH(i,a[x]) printf(" %d%d%d",x,int(i/N),int(i%N));
                puts("");
            };
            complete(s,fixed,profile,expanded,found);
            return;
        }
        int h=-1;
        EACH(i,left) if(h<0 || domains[i].size()<domains[h].size())h=i;
        Mask ban=forbidden(s,fixed,h);
        for(Mask m:domains[h])if(!(ban&m)){
            s[h]=m;
            search(fixed|(1<<h),left^(1<<h));
            if(cut)return;
        }
        s[h]=0;
    }
};
int main(){
    setup();
    int goal,k,sel;
    long long limit;
    while(scanf("%d%d%d%lld",&goal,&k,&sel,&limit)==4){
        FreeSearch t;
        t.profile.goal=goal;t.profile.K=k;t.limit=limit;
        for(int i=0;i<goal;i++){
            int id;
            if(scanf("%d",&id)!=1 || id<0 || id>=N*CELLS)abort();
            t.row[id/CELLS][id/N%N]++;
            t.col[id/CELLS][id%N]++;
        }
        for(int h=0;h<N;h++){
            t.profile.size[h]=-1;
            if(sel>>h&1){
                if(accumulate(t.row[h],t.row[h]+N,0)>k)abort();
                t.generate(t.domains[h],h,0,0,ALL);
            }
        }
        t.search(0,sel);
        printf("END %d %lld %lld %lld\n",t.cut,t.partial,t.expanded,t.leaves);
        fflush(stdout);
    }
}
