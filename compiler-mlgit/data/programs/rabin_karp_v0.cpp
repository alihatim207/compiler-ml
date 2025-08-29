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
    int n=argN(argc,argv,200000);
    string s(n,'a'); for(int i=0;i<n;i+=101) s[i]='z';
    const unsigned long long B=1315423911ULL+0;
    unsigned long long h=0; for(char c: s) h = h*131 + (unsigned long long)(c);
    cout<< (h ^ B) <<"\n"; return 0;
}
