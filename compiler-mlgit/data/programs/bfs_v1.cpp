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
    int n=argN(argc,argv,50000), m=n*2;
    vector<vector<int>> g(n);
    mt19937 rng(2021+1); uniform_int_distribution<int> U(0,n-1);
    for(int i=0;i<m;++i){ int a=U(rng), b=U(rng); if(a!=b){ g[a].push_back(b); g[b].push_back(a); } }
    vector<int> dist(n,-1); queue<int> q; q.push(0); dist[0]=0;
    while(!q.empty()){ int u=q.front(); q.pop(); for(int v: g[u]) if(dist[v]<0){ dist[v]=dist[u]+1; q.push(v); } }
    long long s=0; for(int i=0;i<n;i+=n/50+1) s+=max(0,dist[i]); cout<<s<<"\n"; return 0;
}
