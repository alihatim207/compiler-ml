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
    int n=argN(argc,argv,350); // n^3
    vector<double> A(n*n), B(n*n), C(n*n);
    for(int i=0;i<n*n;++i) A[i]=sin(i), B[i]=cos(i);
    for(int i=0;i<n;++i) for(int k=0;k<n;++k){ double aik=A[i*n+k];
        for(int j=0;j<n;++j) C[i*n+j]+=aik*B[k*n+j]; }
    double s=0; for(int i=0;i<n*n;i+=n+1) s+=C[i];
    cout<<fixed<<setprecision(6)<<s<<"\n"; return 0;
}
