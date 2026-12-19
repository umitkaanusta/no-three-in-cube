// Input per case: goal, node limit, seed size, x-major cell IDs.
// No negative cells, closed planes, tie rules or witness-derived caps.
int seeds(){
    M=2*N;
    setup(); scores();
    long long limit;
    int k;
    while(scanf("%d%lld%d",&goal,&limit,&k)==3){
        Node root;
        root.J=-1;
        root.zcap=M;
        for(int x=0;x<N;x++)root.xcap[x]=root.ycap[x]=M;
        for(int i=0,id;i<k;i++){
            if(scanf("%d",&id)!=1||id<0||id>=N*CELLS)abort();
            root.s[id/CELLS]|=bit(id%CELLS);
        }
        if(verify(root.s)!=k||goal<k||limit<1)abort();
        long long nodes=0,hits=0;
        auto start=chrono::steady_clock::now();
        auto dfs=[&](auto &self,const Node &u)->bool{
            if(nodes==limit)return false;
            nodes++;
            Choices c;
            if(!branch(u,c,true))return true;
            if(u.done==FULL){
                if(verify(u.s)==goal){
                    printf("SET");
                    for(int x=0;x<N;x++){
                        if(root.s[x]&~u.s[x])abort();
                        EACH(i,u.s[x])printf(" %d",x*CELLS+int(i));
                    }
                    puts("");
                    hits++;
                }
                return true;
            }
            for(size_t i=0;i<c.boards.size();i++)if(!self(self,c.at(i)))return false;
            return true;
        };
        bool done=dfs(dfs,root);
        printf("%s %d %d %lld %lld %.6f\n",done?"DONE":"LIMIT",goal,k,nodes,hits,
            chrono::duration<double>(chrono::steady_clock::now()-start).count());
        fflush(stdout);
    }
    return 0;
}
