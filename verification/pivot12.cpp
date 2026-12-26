// Standalone C++17 audit for the v1.2 weight table. Input: weights26.txt.
// A putative independent dominating eleven-set has D <= 19349.
// Sum over p in S of (2*gap[p] + sum_{q!=p} d[p][q]) equals 2*D.
// Some pivot has that expression <= 3518. We test every pivot.
// No axial-root assumption, no symmetry reduction, no numerical solver.
#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <utility>
#include <numeric>
#include <stdexcept>
using namespace std;
constexpr int n=26, N=n*n, K=11;
int lineID[N][N],mass[N][N],w[N],t[N],gap[N],d[N][N],B=0,W=0;
long long visits[K+1]={};
int x(int i){return i/n;}
int y(int i){return i%n;}
void require(bool ok){if(!ok)throw runtime_error("audit failure");}
int main(int argc,char** argv){
    bool control=argc==2 && string(argv[1])=="--control";
    require(argc==1 || control);
    int A,tab[13][13]={};
    require(bool(cin>>A)&&A==11763);
    for(int i=0;i<13;++i)for(int j=i;j<13;++j)
        require(bool(cin>>tab[i][j])&&0<=tab[i][j]&&tab[i][j]<=3000);
    for(int i=0;i<N;++i){
        int a=min(x(i),25-x(i)),b=min(y(i),25-y(i));
        W+=(w[i]=tab[min(a,b)][max(a,b)]);
    }
    // Sweep the grid once per primitive step, starting at the first point on each line.
    int id=0;
    auto inside=[](int a,int b){return a>=0&&a<n&&b>=0&&b<n;};
    vector<int> values[N];
    for(int a=0;a<n;++a)for(int b=(a?1-n:1);b<n;++b)if(gcd(a,b)==1)
    for(int i=0;i<N;++i)if(!inside(x(i)-a,y(i)-b)&&inside(x(i)+a,y(i)+b)){
        ++id;
        vector<int> L;
        int g=(a*b==0?-A:0);
        for(int u=x(i),v=y(i);inside(u,v);u+=a,v+=b){
            L.push_back(u*n+v);g+=w[u*n+v];
        }
        for(int p:L){
            values[p].push_back(g);
            for(int q:L)if(q!=p){
                require(!lineID[p][q]);
                lineID[p][q]=id;mass[p][q]=g;
            }
        }
    }
    for(int p=0;p<N;++p){
        auto v=values[p];sort(v.rbegin(),v.rend());
        require(v.size()>=10); t[p]=v[9];require(t[p]>=2*w[p]);
        int b=2*w[p]+10*(t[p]-2*w[p]);
        for(int g:v)b+=max(0,g-t[p]);
        B=max(B,b);gap[p]=b;
    }
    for(int p=0;p<N;++p){
        gap[p]=B-gap[p];
        for(int q=0;q<N;++q)if(p!=q){
            require(lineID[p][q]>0);
            d[p][q]=max(0,t[p]-mass[p][q])+max(0,t[q]-mass[p][q]);
        }
    }
    int budget=K*B+20*A-2*W;
    require(W==676012&&B==103283&&budget==19349&&10*B+20*A<2*W);
    cout<<"lines "<<id<<" W "<<W<<" B "<<B<<" budget "<<budget<<endl;
    // Positive control only: this separate run relaxes the budget for a
    // prescribed independent set. The default proof run reads no witness.
    vector<int> sites(N);
    iota(sites.begin(),sites.end(),0);
    if(control){
        sites.resize(K);
        budget=0;
        for(int i=0;i<K;++i){
            int v;
            require(bool(cin>>v)&&0<=v&&v<N);
            sites[i]=v; budget+=gap[v];
            for(int j=0;j<i;++j){require(v!=sites[j]); budget+=d[v][sites[j]];}
        }
        cout<<"control budget "<<budget<<endl;
    }
    string extra; require(!(cin>>extra));
    bool found=false;
    for(int p:sites){
        int h=2*budget/K-2*gap[p];
        if(h<0)continue;
        vector<int> pool;
        for(int q:sites)if(q!=p&&d[p][q]<=h)pool.push_back(q);
        sort(pool.begin(),pool.end(),[&](int a,int b){return make_pair(d[p][a],a)<make_pair(d[p][b],b);});
        int s[K]={p};
        auto dfs=[&](auto&& self,int k,int start,int star,int rem)->void{
            ++visits[k];
            if(k==K){require(control);found=true;return;}
            for(int j=start;j+K-k<=int(pool.size());++j){
                int v=pool[j];
                // Each remaining pivot edge costs at least d[p][v].
                if((K-k)*d[p][v]>star)break;
                int price=gap[v];
                bool legal=true;
                for(int i=0;i<k&&legal;++i){
                    price+=d[s[i]][v];
                    for(int l=0;l<i;++l)if(lineID[v][s[i]]==lineID[v][s[l]])legal=false;
                }
                if(legal&&price<=rem){
                    s[k]=v;
                    self(self,k+1,j+1,star-d[p][v],rem-price);
                }
            }
        };
        dfs(dfs,1,0,h,budget-gap[p]);
    }
    if(control){require(found);cout<<"FOUND CONTROL"<<endl;return 0;}
    for(int k=1;k<=K;++k)cout<<k<<" "<<visits[k]<<endl;
    cout<<"PASS: no independent eleven-set within budget."<<endl;
}
