#include <vector>
#include <iostream>
#include <cstdlib>
using namespace std;
int main(int argc,char**argv){
    int n=(argc>1)?atoi(argv[1]):200000;
    vector<char> prime(n+1,1); prime[0]=prime[1]=0;
    for(int p=2;p*p<=n;++p) if(prime[p])
        for(long long x=1LL*p*p;x<=n;x+=p) prime[(size_t)x]=0;
    int cnt=0; for(int i=0;i<=n;++i) cnt+=prime[i];
    cout<<cnt<<"\n"; return 0;
}
