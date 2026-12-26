// Reflection and half-turn search for independent geometric domination.
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
using U=uint64_t;
constexpr int M=900;
static U seed=7;
static unsigned rnd(){seed^=seed<<13;seed^=seed>>7;seed^=seed<<17;return unsigned(seed>>16);}
static int pick(int n){return (uint64_t(rnd())*n)>>32;}
struct Pt{int x,y;};
bool col(Pt a,Pt b,Pt c){return (a.x-c.x)*(b.y-c.y)==(a.y-c.y)*(b.x-c.x);}
int n,k,ty,N,loc[46][46];vector<vector<Pt>> sets;
void setup(int dim,int type){
 n=dim;ty=type;int m=n-1;sets.clear();for(auto&r:loc)fill(begin(r),end(r),-1);
 for(int x=0;x<n;x++)for(int y=0;y<n;y++)if(loc[x][y]<0){
  vector<Pt> p={{x,y}};
  Pt q=ty==0?Pt{m-x,y}:ty==1?Pt{m-x,m-y}:Pt{y,x};
  if(q.x!=x||q.y!=y)p.push_back(q);
  for(auto a:p)loc[a.x][a.y]=sets.size();sets.push_back(p);
 }
 N=sets.size();assert(N<=M);
}
template<int W>struct Bits{
 U b[W];
 void set(int j){b[j/64]|=1ull<<(j&63);}
 int holes()const{int z=0;for(auto v:b)z+=__builtin_popcountll(~v);return z;}
 Bits &operator|=(const Bits &r){for(int i=0;i<W;i++)b[i]|=r.b[i];return *this;}
};
template<int W>struct Explorer{
 using Mask=Bits<W>;
 vector<Mask> data;
 Mask incompatible[M]={},blank={},stop={};
 int best=999,cycle=0;
 int record[32]={};
 long long steps=0;
 Mask &lane(int i,int j){return data[i*N+j];}
 Explorer(){
 data.resize(N*N);assert(N<=64*W);
 for(int i=0;i<N;i++)for(int j=0;j<=i;j++){
  Pt a[4];int z=0;for(auto p:sets[i])a[z++]=p;if(j!=i)for(auto p:sets[j])a[z++]=p;
  Mask b={};bool ok=true;
  for(int x=0;x<z;x++){b.set(loc[a[x].x][a[x].y]);for(int y=0;y<x;y++){
    for(int t=0;t<y;t++)if(col(a[x],a[y],a[t]))ok=false;
    int dx=a[x].x-a[y].x,dy=a[x].y-a[y].y,g=gcd(dx,dy);dx/=g;dy/=g;
    for(int d:{1,-1})for(int u=a[x].x+d*dx,v=a[x].y+d*dy;u>=0&&v>=0&&u<n&&v<n;u+=d*dx,v+=d*dy)b.set(loc[u][v]);
  }}
  if(ok){lane(i,j)=lane(j,i)=b;}else{incompatible[i].set(j);incompatible[j].set(i);}
 }
 for(int j=N;j<64*W;j++)blank.set(j);
 stop=blank;for(int i=0;i<N;i++)if(sets[i].size()!=2)stop.set(i);
 }
 void emit(int *s,Mask z){
  int h=z.holes();if(h>=best)return;best=h;copy(s,s+k,record);
  cout<<n<<" "<<ty<<" "<<2*k<<" "<<best<<" "<<steps<<" ";for(int j=0;j<k;j++)for(auto p:sets[s[j]])cout<<p.x+1<<" "<<p.y+1<<" ";cout<<endl;
 }
 int q[M],val[M];Mask masks[M];
 int options(int *s,int sz,Mask &now,int omit=-1){
  Mask block=stop;now=blank;
  for(int i=0;i<sz;i++){
    int r=s[i];block|=incompatible[r];
    for(int j=0;j<=i;j++)now|=lane(r,s[j]);
  }
  block|=now;if(omit>=0)block.set(omit);
  int nb=0;
  for(int i=0;i<W;i++)for(U t=~block.b[i];t;t&=t-1){
    int v=64*i+__builtin_ctzll(t);q[nb]=v;nb++;
  }
  return nb;
 }
 int evaluate(int *s,int sz,Mask now,int cnt,int sample){
  int score=10000,who=-1;
  if(cnt>sample){for(int i=0;i<sample;i++)swap(q[i],q[i+pick(cnt-i)]);cnt=sample;}
  for(int i=0;i<cnt;i++){
    int v=q[i];Mask b=now;b|=lane(v,v);
    for(int j=0;j<sz;j++)b|=lane(s[j],v);
    int a=b.holes();
    if(a<score||(a==score&&pick(3)==0)){score=a;who=i;}
    val[i]=a;masks[i]=b;
  }
  return who;
 }
 void run(double seconds){
   int S[32]={},tmp[32]={},elite[32]={};
   clock_t end=clock()+seconds*CLOCKS_PER_SEC;
   while(clock()<end&&best){
    int score=1000;
    Mask z;
    if(best<999 && pick(5)==0){
     copy(record,record+k,S);score=best;
    }else{
      for(int i=0;i<k;i++){
       int m=options(S,i,z); if(!m)break;
       int h=evaluate(S,i,z,m,2+pick(i+3));
       S[i]=q[h];if(i+1==k){score=val[h];emit(S,masks[h]);}
      }
    }
    if(score==1000)continue;
    copy(S,S+k,elite);int eb=score;
    int last=-1,stagnant=0;
    for(int it=0;it<1700&&best&&stagnant<450;it++){
     ++steps;stagnant++;
     int del=1;int r=pick(100);
     if(r<30)del=2;if(r<10)del=3;if(r<3)del=4;del=min(k-1,del);
     for(int t=1;t<=del;t++){int a=pick(k-t+1);if(S[a]==last&&a>0)a--;swap(S[a],S[k-t]);}
     int old[5];copy(S+k-del,S+k,old);
     double temp=max(.35,(2.3-(it%320)*.007)*n/26.0);
     int next=10000;
     for(int i=k-del;i<k;i++){
       int m=options(S,i,z,i==k-del?old[0]:-1); if(!m)break;
       int h=evaluate(S,i,z,m,(i==k-1)?256:4+pick(18));
       S[i]=q[h];if(i==k-1){next=val[h];if(next<best)emit(S,masks[h]);}
     }
     if(next<=score||(next<score+20 && rnd()*2.3283064365386963e-10<exp((score-next)/temp))){
      score=next;last=S[k-1];
      if(score<eb){eb=score;copy(S,S+k,elite);stagnant=0;}
     }else{copy(old,old+del,S+k-del);last=-1;}
     if(stagnant%101==100){copy(elite,elite+k,S);score=eb;}
    }
   }
   cerr<<n<<" type "<<ty<<" k "<<2*k<<" best "<<best<<" steps "<<steps<<endl;
 }
};
int main(int argc,char**argv){
 if(argc<6)return 1;seed=atoll(argv[5]);k=atoi(argv[2])/2;setup(atoi(argv[1]),atoi(argv[3]));double sec=atof(argv[4]);
 if(N<=192)Explorer<3>().run(sec);else if(N<=384)Explorer<6>().run(sec);else if(N<=512)Explorer<8>().run(sec);else Explorer<14>().run(sec);
}
