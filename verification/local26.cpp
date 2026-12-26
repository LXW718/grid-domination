// C++17. Test all 18-point subsets of the displayed solution for n=26.
// Compile: g++ -std=c++17 -O3 local26.cpp -o local26
// This proves a restricted exclusion only, not the global minimum.
#include <algorithm>
#include <array>
#include <cassert>
#include <bitset>
#include <iostream>
#include <vector>
using namespace std;
struct P { int x,y; };
bool col(P a,P b,P c){
    return (a.x-c.x)*(b.y-c.y)==(a.y-c.y)*(b.x-c.x);
}
const vector<P> reference={{5,10},{6,6},{8,9},{9,15},{10,5},{11,14},{11,15},{12,16},{12,18},{13,14},{13,16},{14,11},{14,13},{15,9},{15,11},{16,12},{16,13},{17,22},{18,12},{19,18},{21,21},{22,17}};
using Mask=bitset<192>;
int minH=676,maxH=0;
bool shorter(vector<P> const& core){
    vector<P> h;
    // Every possible addition must be outside every secant of core.
    for(int x=1;x<=26;x++)for(int y=1;y<=26;y++){
        bool ok=true;
        for(int i=0;i<18&&ok;i++)for(int j=0;j<i;j++)
            if(col(core[i],core[j],{x,y})){ok=false;break;}
        if(ok)h.push_back({x,y});
    }
    int m=h.size(); minH=min(minH,m);maxH=max(maxH,m);
    if(m>192)throw logic_error("increase mask size");
    if(!m)return true;
    Mask all; vector<Mask> one(m),two(m*m);
    for(int i=0;i<m;i++){
        all.set(i);one[i].set(i);
        for(int j=0;j<i;j++){
            for(P c:core)if(col(h[i],h[j],c)){
                one[i].set(j);one[j].set(i);break;
            }
            for(int k=0;k<j;k++)if(col(h[i],h[j],h[k])){
                two[i*m+j].set(k);two[i*m+k].set(j);two[j*m+k].set(i);
            }
        }
    }
    // one[i] contains i itself and hits of lines through i and a core point.
    // two[i*m+j] (i>j) contains third points hit by the line through i and j.
    for(int i=0;i<m;i++){
        if(one[i]==all)return true;
        for(int j=0;j<i;j++){
            if(one[i][j])continue;
            auto both=one[i]|one[j]|two[i*m+j];
            if(both==all)return true;
            for(int k=0;k<j;k++)if(!both[k] &&
               (both|one[k]|two[i*m+k]|two[j*m+k])==all)return true;
        }
    }
    return false;
}
int main(){
    int checked=0;
    for(int a=0;a<22;a++)for(int b=0;b<a;b++)
    for(int c=0;c<b;c++)for(int d=0;d<c;d++){
        vector<P> core;
        for(int i=0;i<22;i++)if(i!=a&&i!=b&&i!=c&&i!=d)core.push_back(reference[i]);
        if(shorter(core)){cout<<"shorter extension exists: omit "<<a<<" "<<b<<" "<<c<<" "<<d<<endl;return 1;}
        checked++;
    }
    cout<<"cores checked = "<<checked<<"; uncovered range = "<<minH<<".."<<maxH<<"; no completion with at most 3 additions."<<endl;
    return checked!=7315;
}
