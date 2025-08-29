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
    int n=argN(argc,argv,40000);
    vector<int> a(n); iota(a.begin(),a.end(),0);
    mt19937 rng(5678+0); shuffle(a.begin(),a.end(),rng);
    for(int i=0;i<n-1;++i){ int m=i; for(int j=i+1;j<n;++j) if(a[j]<a[m]) m=j; swap(a[i],a[m]); }
    long long s=0; for(int i=0;i<n;i+=n/20+1) s+=a[i]; cout<<s<<"\n"; return 0;
}
