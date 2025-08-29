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

long long gcdll(long long a,long long b){ while(b){ long long t=a%b; a=b; b=t; } return a; }
int main(int argc,char**argv){
    int n=argN(argc,argv,250000);
    long long g=0; for(int i=1;i<=n;i++) g=gcdll(g, i*123457LL + 0*891011LL);
    cout<<g<<"\n"; return 0;
}
