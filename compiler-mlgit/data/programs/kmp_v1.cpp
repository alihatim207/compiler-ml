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

vector<int> pi(const string& s){ int n=s.size(); vector<int> p(n); for(int i=1;i<n;++i){ int j=p[i-1]; while(j>0 && s[i]!=s[j]) j=p[j-1]; if(s[i]==s[j]) ++j; p[i]=j; } return p; }
int main(int argc,char**argv){
    int n=argN(argc,argv,200000);
    string s(n,'a'); for(int i=0;i<n;i+=37) s[i]='b';
    auto p=pi(s); long long sum=0; for(int i=0;i<n;i+=n/50+1) sum+=p[i];
    cout<<sum<<"\n"; return 0;
}
