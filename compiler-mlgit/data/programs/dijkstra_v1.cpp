#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <limits>
#include <numeric>
#include <queue>
#include <random>
#include <string>
#include <utility>
#include <vector>
using namespace std;
int argN(int argc, char** argv, int def=100000){ return (argc>1)?atoi(argv[1]):def; }

int main(int argc,char**argv){
    int n=argN(argc,argv,40000), m=n*2;
    vector<vector<pair<int,int>>> g(n);
    mt19937 rng(3033+1); uniform_int_distribution<int> U(0,n-1); uniform_int_distribution<int> W(1,10);
    for(int i=0;i<m;++i){ int a=U(rng), b=U(rng); if(a!=b) g[a].push_back({b,W(rng)}); }
    const int INF=1e9; vector<int> d(n,INF); d[0]=0;
    using P=pair<int,int>; priority_queue<P, vector<P>, greater<P>> pq; pq.push({0,0});
    while(!pq.empty()){ auto [du,u]=pq.top(); pq.pop(); if(du!=d[u]) continue; for(auto [v,w]:g[u]) if(d[v]>du+w){ d[v]=du+w; pq.push({d[v],v}); } }
    long long s=0; for(int i=0;i<n;i+=n/50+1) s+= (d[i]<INF? d[i]:0); cout<<s<<"\n"; return 0;
}
