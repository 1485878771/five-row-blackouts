// Build the sparse rational representation for a 5-row grid.
// Row indices here are 0..4. Point 5*t+r is in row r, t steps before the new column.
#include <bits/stdc++.h>
using namespace std;
using U=uint64_t;
int letter[11], opposite[5];
vector<array<int,4>> tilted;
bool later[30][30];
int idx[30][30], shiftBit[128], bitCount;

struct State {
    unsigned suffix=0, mask=0; // five previous columns, used edges and empty flag
    array<U,2> vis{};          // visible singletons and pairs that can reappear
    bool operator==(const State &o) const {
        return suffix==o.suffix && mask==o.mask && vis==o.vis;
    }
};
struct Hash {
    size_t operator()(const State &s) const {
        U h=s.suffix*11995408973635179863ull+s.mask;
        for(U e:s.vis) h=(h^e)*11400714819323198485ull+(h>>19);
        return h^(h>>31);
    }
};

void setup() {
    for(int b=1;b<=3;b++) for(int d=1;b+d<=4;d++)
    for(int a=1;a<=b*d;a++) if(b*d%a==0) {
        int c=b*d/a;
        for(int r=b;r+d<5;r++) {
            array<int,4> v={(a+c)*5+r,c*5+r-b,a*5+r+d,r-b+d};
            sort(v.begin(),v.end());
            tilted.push_back(v);
            // Look backward t steps from a future rightmost corner.
            for(int x:v) for(int y:v) if(x<=y)
                for(int t=1;t<=x/5;t++) later[x-5*t][y-5*t]=true;
        }
    }
    for(int i=0;i<25;i++) for(int j=i;j<25;j++)
        if(later[i][j]) idx[i][j]=bitCount++;
    assert(tilted.size()==18 && bitCount==78);
    for(int i=0;i<25;i++) for(int j=i;j<25;j++) if(later[i][j])
        shiftBit[idx[i][j]]=later[i+5][j+5]?idx[i+5][j+5]:-1;
}

bool step(const State &s,int k,State &out) {
    unsigned w=s.suffix*32+letter[k];
    out.suffix=w&((1u<<25)-1);
    out.mask=s.mask|(k<5?0:1<<(k-5));
    int hits[18], nh=0;
    for(const auto &v:tilted) {
        if(!(w>>(v.back()/5*5))) continue; // shape crosses the left boundary
        int i=-1,j=-1,num=0;
        for(int x:v) if(!(w>>x&1)) {
            if(!num) i=x;
            j=x; num++;
        }
        if(num>2) continue;
        if(!num) {
            if(out.mask&64) return false;
            out.mask|=64; continue;
        }
        // Test against every axis-aligned rectangle in the completed word.
        int a=i%5,b=j%5,u=i/5,t=j/5,m=w>>(5*u)&31,n=w>>(5*t)&31;
        if(num==1) { if(m&opposite[a]) return false; }
        else if(u==t) { if(opposite[a]>>b&1) return false; }
        else if(a==b) { if(m&n) return false; }
        else if((m>>b&1)&&(n>>a&1)) return false;

        // Compare within this column, then with earlier tilted rectangles.
        int tag=i*32+j;
        for(int e=0;e<nh;e++) if(hits[e]==tag) return false;
        hits[nh++]=tag;
        if(u && later[i-5][j-5]) {
            int z=idx[i-5][j-5];
            if(s.vis[z/64]>>(z%64)&1) return false;
        }
        if(later[i][j]) {
            int z=idx[i][j];
            out.vis[z/64]|=1ull<<(z%64);
        }
    }
    for(int h=0;h<2;h++) for(U e=s.vis[h];e;e&=e-1) {
        int z=64*h+__builtin_ctzll(e),t=shiftBit[z];
        if(t>=0) out.vis[t/64]|=1ull<<(t%64);
    }
    return true;
}

struct Row { int a[11]={},m=0; };
void process(int part) {
    assert(__builtin_popcount(part)==2 && part<32);
    int l=5;
    for(int i=0;i<5;i++) {
        letter[i]=1<<i;
        opposite[i]=(part>>i&1)?31^part:part;
        if(part>>i&1) for(int j=0;j<5;j++) if(!(part>>j&1))
            letter[l++]=(1<<i)|(1<<j);
    }
    unordered_map<State,int,Hash> id;
    vector<State> que(1); id[que[0]]=1;
    vector<Row> g(1); // 0 stands for failure
    for(int x=0;x<(int)que.size();x++) {
        State s=que[x]; Row r;
        for(int k=0;k<11;k++) if(k<5||!(s.mask>>(k-5)&1)) {
            State t;
            if(!step(s,k,t)) continue;
            auto [it,add]=id.emplace(t,que.size()+1);
            if(add) que.push_back(t);
            r.a[r.m++]=it->second;
        }
        g.push_back(r);
    }
    cerr<<"part "<<part<<" nodes "<<que.size()<<endl;
    vector<int> color(g.size());
    for(int i=1;i<(int)g.size();i++) color[i]=(que[i-1].mask&63)==63;
    id.clear();
    // Retain multiplicities but forget the names of letters.
    int nc=2;
    for(;;) {
        map<array<int,12>,int> names;
        vector<int> next(color.size());
        for(int i=0;i<(int)g.size();i++) {
            array<int,12> key={}; key[0]=color[i];
            for(int j=0;j<g[i].m;j++) key[j+1]=color[g[i].a[j]];
            sort(key.begin()+1,key.begin()+1+g[i].m,greater<int>());
            next[i]=names.emplace(key,names.size()).first->second;
        }
        if((int)names.size()==nc) break;
        color.swap(next); nc=names.size();
    }
    cerr<<"classes "<<nc-1<<endl;
    ofstream f("p"+to_string(part)+".txt");
    f<<nc-1<<" "<<color[1]<<"\n";
    vector<bool> seen(nc);
    for(int i=1;i<(int)g.size();i++) if(int v=color[i];v&&!seen[v]) {
        seen[v]=1;
        f<<v<<" "<<((que[i-1].mask&63)==63);
        for(int j=0;j<g[i].m;j++) if(int z=color[g[i].a[j]]) f<<" "<<z;
        f<<"\n";
    }
}
int main() {
    setup();
    for(int part:{3,5,9,17,6,10}) process(part);
}
