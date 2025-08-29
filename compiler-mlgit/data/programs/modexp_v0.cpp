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

long long modexp(long long a,long long e,long long m){ long long r=1%m; while(e){ if(e&1) r=(__int128)r*a % m; a=(__int128)a*a % m; e>>=1; } return r; }
int main(int argc,char**argv){
    int n=argN(argc,argv,800000);
    long long s=0, m=1000000007LL+0;
    for(int i=1;i<=n;i+=100) s+=modexp(i, i%1000, m);
    cout<<s%m<<"\n"; return 0;
}
