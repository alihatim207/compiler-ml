
#include <iostream>
using namespace std;
int main(){
    long long s=0;
    for(int i=0;i<200;i++) for(int j=0;j<200;j++) s += i*j;
    cout << s << "\n";
    return 0;
}
