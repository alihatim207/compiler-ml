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

int part(vector<int>& a,int l,int r){ int x=a[r], i=l-1; for(int j=l;j<r;++j) if(a[j]<=x) swap(a[++i],a[j]); swap(a[i+1],a[r]); return i+1; }
void qsortv(vector<int>& a,int l,int r){ if(l<r){ int p=part(a,l,r); qsortv(a,l,p-1); qsortv(a,p+1,r); } }
int main(int argc,char**argv){
    int n=argN(argc,argv,120000);
    vector<int> a(n); iota(a.begin(),a.end(),0);
    mt19937 rng(1415+1); shuffle(a.begin(),a.end(),rng);
    qsortv(a,0,n-1); long long s=0; for(int i=0;i<n;i+=n/40+1) s+=a[i]; cout<<s<<"\n"; return 0;
}
