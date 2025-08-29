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

void mergeVec(vector<int>& a,int l,int m,int r){
    int n1=m-l+1,n2=r-m; vector<int> L(n1),R(n2);
    for(int i=0;i<n1;++i)L[i]=a[l+i]; for(int j=0;j<n2;++j)R[j]=a[m+1+j];
    int i=0,j=0,k=l; while(i<n1 && j<n2) a[k++]=(L[i]<=R[j])?L[i++]:R[j++];
    while(i<n1) a[k++]=L[i++]; while(j<n2) a[k++]=R[j++];
}
void msort(vector<int>& a,int l,int r){ if(l>=r) return; int m=(l+r)/2; msort(a,l,m); msort(a,m+1,r); mergeVec(a,l,m,r); }
int main(int argc,char**argv){
    int n=argN(argc,argv,120000);
    vector<int> a(n); iota(a.begin(),a.end(),0);
    mt19937 rng(1213+0); shuffle(a.begin(),a.end(),rng);
    msort(a,0,n-1); long long s=0; for(int i=0;i<n;i+=n/40+1) s+=a[i]; cout<<s<<"\n"; return 0;
}
