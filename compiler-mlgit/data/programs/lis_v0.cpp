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
    int n=argN(argc,argv,120000);
    vector<int> a(n); iota(a.begin(),a.end(),0);
    mt19937 rng(5051+0); shuffle(a.begin(),a.end(),rng);
    vector<int> dp; dp.reserve(n);
    for(int x: a){ auto it=lower_bound(dp.begin(),dp.end(),x); if(it==dp.end()) dp.push_back(x); else *it=x; }
    cout<<dp.size()<<"\n"; return 0;
}
