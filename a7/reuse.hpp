// Included inside namespace pp after central.cpp. Each ring belongs to
// one open plane in one partialS call, so fixed points and cap never vary.
struct Memo {
    struct Entry { Mask available, witness; int upper; bool exact; };
    Entry data[8];
    unsigned used=0;
    static inline atomic<long long> calls{0},yes{0},no{0};
    long long lookups=0,positive=0,negative=0;
    ~Memo(){
        if(lookups){calls+=lookups;yes+=positive;no+=negative;}
    }
    int get(Mask fixed,Mask free,int cap,int floor){
        lookups++;
        for(unsigned k=0;k<min(used,8u);k++){
            auto &e=data[(used-1-k)%8];
            if(e.upper<floor && !(free&~e.available)){
                negative++;
                return floor-1;
            }
            if(e.exact && e.upper==cap && !(e.witness&~free)){
                positive++;
                return cap;
            }
        }
        // Same enumeration as capacity(), saving a successful board.
        int r=0,c=0;
        Mask m=fixed|free;
        for(int i=0;i<N;i++)r+=min(2,pop(m&rowm[i])),c+=min(2,pop(m&colm[i]));
        Mask witness=0;
        auto save=[&](Mask board){witness=board&~fixed;return true;};
        for(int v=min({r,c,cap});v>=max(floor,pop(fixed));v--)
            if(fill_rows(free,fixed,FULL,2*N-v,save)){
                data[used++%8]={free,witness,v,true};
                return v;
            }
        data[used++%8]={free,0,floor-1,false};
        return floor-1;
    }
};
