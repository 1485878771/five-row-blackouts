// Independent short-board check. Enumerate rectangles by their diagonals.
// Two rectangles agree after erasure iff their symmetric difference is all black.
#include <bits/stdc++.h>
using namespace std;
using U = uint64_t;
int n;
vector<U> forbid[12][32];
int edge[6];
long long nodes,accepted;
void visit(int x,int unused,U black){
    ++nodes;
    if(x==n){assert(!unused);++accepted;return;}
    auto put=[&](int word,int next){
        U b=black | (U(word)<<(5*x));
        for(U diff:forbid[x][word]) if((diff&b)==diff) return;
        visit(x+1,next,b);
    };
    if(n-x>__builtin_popcount(unused))
        for(int r=0;r<5;++r)put(1<<r,unused);
    for(int i=0;i<6;++i)if(unused>>i&1)put(edge[i],unused^(1<<i));
}
int main(){
    for(n=8;n<=10;++n){
        for(auto& a:forbid)for(auto& v:a)v.clear();
        map<array<int,3>,vector<U>> diagonals;
        vector<U> rectangles;
        for(int i=0;i<5*n;++i)for(int j=0;j<i;++j){
            int dx=i/5-j/5,dy=i%5-j%5;
            auto& group=diagonals[{i/5+j/5,i%5+j%5,dx*dx+dy*dy}];
            U pair=(1ull<<i)|(1ull<<j);
            for(U other:group)rectangles.push_back(pair|other);
            group.push_back(pair);
        }
        set<U> diffs;
        for(U a:rectangles)for(U b:rectangles)if(a<b){
            U d=a^b;bool ok=true;
            for(U t=d;t;t>>=5) if(__builtin_popcount(t&31)>2)ok=false;
            if(ok)diffs.insert(d);
        }
        for(U d:diffs){
            int x=(63-__builtin_clzll(d))/5;
            int last=d>>(5*x);
            for(int w=1;w<32;++w)if((w&last)==last)forbid[x][w].push_back(d);
        }
        nodes=accepted=0;
        for(int part=1;part<32;part++)if(__builtin_popcount(part)==2){
            int k=0;
            for(int a=0;a<5;a++)for(int b=0;b<5;b++)
                if((part>>a&1)&&!(part>>b&1))edge[k++]=(1<<a)|(1<<b);
            visit(0,63,0);
        }
        cout<<n<<" rectangles="<<rectangles.size()<<" prefixes="<<nodes<<" accepted="<<accepted<<endl;
        assert(accepted==(n==8?4:n==9?44:350));
    }
}
