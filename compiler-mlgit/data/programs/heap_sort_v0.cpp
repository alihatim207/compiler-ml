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
    int n=argN(argc,argv,150000);
    vector<int> a(n); iota(a.begin(),a.end(),0);
    mt19937 rng(1617+0); shuffle(a.begin(),a.end(),rng);
    make_heap(a.begin(),a.end()); // max-heap
    sort_heap(a.begin(),a.end());
    long long s=0; for(int i=0;i<n;i+=n/40+1) s+=a[i]; cout<<s<<"\n"; return 0;
}
