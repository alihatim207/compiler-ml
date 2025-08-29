#include <iostream>
#include <cstdlib>
using namespace std;
long long gcd(long long a,long long b){ while(b){ long long t=a%b; a=b; b=t; } return a; }
int main(int argc,char**argv){
    int n=(argc>1)?atoi(argv[1]):200000;
    long long g=0; for(int i=1;i<=n;i++) g=gcd(g,i*1234567LL + 890123LL);
    cout<<g<<"\n"; return 0;
}
