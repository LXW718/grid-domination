// Independent exact audit. Build with C++17 -O3. Supply weights26.txt on stdin.
// Uses only determinants to group lines. No gcd, orbit pruning or score sorting
// in the search. Enumerates all affordable rooted sets through size 10.
#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace std;
namespace {
constexpr int n=26, N=n*n;
using Z=int64_t;
int x(int p){return p%n;}
int y(int p){return p/n;}
bool aligned(int p,int q,int r){
    return (x(p)-x(r))*(y(q)-y(r))==(x(q)-x(r))*(y(p)-y(r));
}
void check(bool ok){if(!ok) throw runtime_error("certificate failed");}
Z val[N], line[N][N], cut[N], gap[N], penalty[N][N], budget;
void prepare(){
    Z A, w[13][13]={}, W=0, M=0, minSlack=1000000;
    check(bool(cin>>A) && A==11763);
    for(int i=0;i<13;++i) for(int j=i;j<13;++j){
        check(bool(cin>>w[i][j]) && 0<=w[i][j] && w[i][j]<3000);
        w[j][i]=w[i][j];
    }
    string extra; check(!(cin>>extra));
    for(int p=0;p<N;++p)
        W+=val[p]=w[min(x(p),25-x(p))][min(y(p),25-y(p))];
    for(int p=0;p<N;++p){
        bool seen[N]={};
        vector<Z> weights;
        for(int q=0;q<N;++q) if(q!=p && !seen[q]){
            Z v=(x(p)==x(q) || y(p)==y(q))?-A:0;
            int ids[n], m=0;
            for(int r=0;r<N;++r) if(aligned(p,q,r)){
                v+=val[r];
                check(m<n);
                ids[m++]=r;
            }
            for(int k=0;k<m;++k) if(ids[k]!=p){
                const int j=ids[k];check(!seen[j]);seen[j]=true;line[p][j]=v;
            }
            weights.push_back(v);
        }
        check(weights.size()>=10);
        sort(weights.rbegin(),weights.rend());
        cut[p]=weights[9];
        minSlack=min(minSlack,cut[p]-2*val[p]);
        Z score=-18*val[p];
        for(int k=0;k<10;++k) score+=weights[k];
        gap[p]=score;
        M=max(M,score);
    }
    for(int p=0;p<N;++p){
        gap[p]=M-gap[p];
        for(int q=0;q<N;++q) if(p!=q){
            check(line[p][q]==line[q][p]);
            penalty[p][q]=max<Z>(0,cut[p]-line[p][q])+max<Z>(0,cut[q]-line[p][q]);
        }
    }
    budget=11*M+20*A-2*W;
    check(W==676012 && M==103283 && minSlack==2647 && budget==19349);
    check(10*M+20*A<2*W && budget<2*A);
    cout<<"W="<<W<<" M="<<M<<" minSlack="<<minSlack<<" budget="<<budget<<endl;
}
struct Candidate {int p; Z cost;};
Candidate candidates[11][N];
int chosen[11];
array<Z,11> tally{};
void expand(int k,int count,Z left){
    ++tally[k];
    if(k==10) throw runtime_error("affordable rooted ten-set found");
    for(int i=0;i<count;++i){
        const auto a=candidates[k][i];
        chosen[k]=a.p;
        const Z rem=left-a.cost;
        int m=0;
        for(int j=i+1;j<count;++j){
            const auto b=candidates[k][j];
            const Z price=b.cost+penalty[a.p][b.p];
            if(price>rem) continue;
            int u=0;
            while(u<k && !aligned(a.p,b.p,chosen[u])) ++u;
            if(u==k) candidates[k+1][m++]={b.p,price};
        }
        expand(k+1,m,rem);
    }
}
}
int main(){
    prepare();
    for(int p=0;p<N;++p)
    for(int i=0;i<n;++i) if(i!=x(p))
    for(int j=0;j<n;++j) if(j!=y(p)){
        const int q=n*y(p)+i, r=n*j+x(p);
        Z left=budget-gap[p]-gap[q]-gap[r]-penalty[p][q]-penalty[q][r]-penalty[r][p];
        if(left<0) continue;
        chosen[0]=p;chosen[1]=q;chosen[2]=r;
        int m=0;
        for(int v=0;v<N;++v){
            if(aligned(v,p,q)||aligned(v,p,r)||aligned(v,q,r))continue;
            const Z price=gap[v]+penalty[v][p]+penalty[v][q]+penalty[v][r];
            if(price<=left)candidates[3][m++]={v,price};
        }
        expand(3,m,left);
    }
    cout<<"All affordable rooted sets of sizes 3..10:";
    for(int k=3;k<=10;++k)cout<<' '<<tally[k];
    cout<<endl;
    check(tally==array<Z,11>{0,0,0,318188,10015980,45858468,47886448,11841980,670164,3600,0});
    cout<<"PASS: no affordable rooted ten-set. I_26 >= 12."<<endl;
}
