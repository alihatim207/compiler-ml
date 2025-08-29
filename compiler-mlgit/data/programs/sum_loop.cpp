
#include <vector>
#include <numeric>
#include <iostream>
#include <cstdlib>

int main(int argc, char** argv){
    int n = (argc>1) ? std::atoi(argv[1]) : 100000;
    std::vector<int> a(n);
    std::iota(a.begin(), a.end(), 1);
    long long s = 0;
    for (int i = 0; i < n; ++i) s += a[i];
    std::cout << s << "\n"; // keep some output so the compiler can't drop the loop
    return 0;
}
