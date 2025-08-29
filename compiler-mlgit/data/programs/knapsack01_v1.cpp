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
    int n=argN(argc,argv,4000), W=2000;
    vector<int> w(n), val(n);
    mt19937 rng(4045+1); uniform_int_distribution<int> WW(1,50), VV(1,50);
    for(int i=0;i<n;++i){ w[i]=WW(rng); val[i]=VV(rng); }
    vector<int> dp(W+1,0);
    for(int i=0;i<n;++i) for(int x=W;x>=w[i];--x) dp[x]=max(dp[x], dp[x-w[i]]+val[i]);
    cout<<dp[W]<<"\n"; return 0;
}
