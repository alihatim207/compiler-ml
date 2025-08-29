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
    int n=argN(argc,argv,15000);
    vector<int> a(n); iota(a.begin(),a.end(),0);
    mt19937 rng(91011+0); shuffle(a.begin(),a.end(),rng);
    bool swapped=true; while(swapped){ swapped=false; for(int i=1;i<n;++i) if(a[i-1]>a[i]){ swap(a[i-1],a[i]); swapped=true; } }
    long long s=0; for(int i=0;i<n;i+=n/30+1) s+=a[i]; cout<<s<<"\n"; return 0;
}
