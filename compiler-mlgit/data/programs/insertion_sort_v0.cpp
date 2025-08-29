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
    int n=argN(argc,argv,50000);
    vector<int> a(n); iota(a.begin(),a.end(),0);
    mt19937 rng(1234+0); shuffle(a.begin(),a.end(),rng);
    for(int i=1;i<n;++i){ int x=a[i], j=i-1; while(j>=0 && a[j]>x){ a[j+1]=a[j]; --j; } a[j+1]=x; }
    long long s=0; for(int i=0;i<n;i+=n/20+1) s+=a[i];
    cout<<s<<"\n"; return 0;
}
