// Raw triples F(x=i), B(y=j), C(y=k) with specified plane size,
// matching shared rows, shared-line occupancies summing to at most two.
// Count before checking triples meeting all three planes.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wreturn-type"
#define main central_driver
#include "central.cpp"
#undef main
#pragma clang diagnostic pop
long long sides[N][1<<N],front[N][N][1<<N][1<<N];
int main(int argc,char **argv){
    if(argc!=2)return 1;
    setup();
    int size=atoi(argv[1]);
    auto start=chrono::steady_clock::now();
    long long boards=0;
    auto take=[&](Mask m){
        boards++;
        int row[N];
        for(int i=0;i<N;i++){
            row[i]=(m>>(i*N))&FULL;
            sides[i][row[i]]++;
        }
        for(int j=0;j<N;j++)for(int k=j+1;k<N-j;k++)
            if(pop(row[j])+pop(row[k])<=2)front[j][k][row[j]][row[k]]++;
        return false;
    };
    enumerate(0,size,take);
    for(int i=0;2*i<N;i++)for(int j=0;j<N;j++)for(int k=j+1;k<N-j;k++){
        long long cost=0;
        for(int a=0;a<=FULL;a++)for(int b=0;b<=FULL;b++)
            cost+=front[j][k][a][b]*sides[i][a]*sides[i][b];
        printf("%d %d %d %lld\n",i,j,k,cost);
    }
    fprintf(stderr,"catalogue %d %d %lld %.4fs\n",N,size,boards,
            chrono::duration<double>(chrono::steady_clock::now()-start).count());
}
