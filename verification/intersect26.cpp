// Independent check of the stronger, relaxed completion test.
// Input: the 22 pairs of coordinates on standard input, in any order.
#include <algorithm>
#include <array>
#include <bitset>
#include <iostream>
#include <numeric>
#include <cstdlib>
#include <vector>
using namespace std;

constexpr int N=26, B=N*N;
using Mask=bitset<B>;
Mask lineThrough[B][B];
int lo=B, hi=0, countC=0;
long long pairsChecked=0;

void buildLines() {
    // Trace rays in both directions in primitive lattice steps.
    for(int q=0;q<B;++q) for(int x=0;x<B;++x) if(q!=x) {
        int dx=x/N-q/N, dy=x%N-q%N;
        int g=std::gcd(abs(dx),abs(dy));
        dx/=g; dy/=g;
        for(int t=1-N;t<N;++t) {
            int i=q/N+t*dx, j=q%N+t*dy;
            if(0<=i && i<N && 0<=j && j<N) lineThrough[q][x].set(i*N+j);
        }
    }
}

bool exclude(const vector<int>& c) {
    Mask freeSites;
    freeSites.set();
    for(int i:c) for(int j:c) if(i<j) freeSites &= ~lineThrough[i][j];
    vector<int> h;
    vector<Mask> single;
    for(int q=0;q<B;++q) if(freeSites[q]) {
        h.push_back(q);
        Mask s;
        for(int i:c) s |= lineThrough[q][i];
        single.push_back(s);
    }
    const int m=h.size();
    lo=min(lo,m); hi=max(hi,m);
    if(m<3) return false;
    for(int i=0;i<m;++i) for(int j=0;j<i;++j) {
        ++pairsChecked;
        int x=h[i], y=h[j];
        Mask candidates=freeSites;
        candidates.reset(x);
        candidates.reset(y);
        for(int r=0;r<m && candidates.any();++r) {
            int q=h[r];
            if(single[r][x] || single[r][y] || lineThrough[x][y][q]) continue;
            candidates &= single[r] | lineThrough[q][x] | lineThrough[q][y];
        }
        if(candidates.any()) return false;
    }
    ++countC;
    return true;
}

int main() {
    array<int,22> ref;
    Mask seen;
    for(int& p:ref) {
        int x,y;
        if(!(cin>>x>>y) || x<1 || y<1 || x>N || y>N) return 2;
        p=(x-1)*N+y-1;
        if(seen[p]) return 2;
        seen.set(p);
    }
    buildLines();
    // Positive control. Removing three members leaves a completable core.
    vector<int> control(ref.begin()+3, ref.end());
    if(exclude(control) || lo<3) {
        cerr<<"Expected the known three-point completion to survive.\n";
        return 1;
    }
    lo=B; hi=0; pairsChecked=0; countC=0;
    array<int,22> keep{};
    fill(keep.begin()+4,keep.end(),1);
    do {
        vector<int> core;
        for(int j=0;j<22;++j) if(keep[j]) core.push_back(ref[j]);
        if(!exclude(core)) {
            cerr<<"A pair survived the constraints or too few holes remain.\n";
            return 1;
        }
    } while(next_permutation(keep.begin(),keep.end()));
    cout<<"cores="<<countC<<" holes="<<lo<<".."<<hi<<" pairs="<<pairsChecked<<" survivors=0\n";
    return (countC==7315 && lo==22 && hi==143) ? 0 : 1;
}
