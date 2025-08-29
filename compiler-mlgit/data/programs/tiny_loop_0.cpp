
#include <iostream>
#include <cstdlib>
using namespace std;
int main(int argc, char** argv){
    int n = (argc>1)?atoi(argv[1]):100;
    long long s=0;
    for(int i=0;i<n;i++) s += i;
    cout<<s<<"\n";
    return 0;
}
