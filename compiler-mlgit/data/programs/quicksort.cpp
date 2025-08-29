// data/programs/quicksort.cpp
#include <algorithm> // swap, shuffle
#include <vector>    // vector
#include <numeric>   // iota
#include <iostream>  // cout
#include <random>    // mt19937, random_device
#include <cstdlib>   // atoi

using namespace std;

int partition(vector<int> &a, int l, int r)
{
    int x = a[r], i = l - 1;
    for (int j = l; j < r; ++j)
        if (a[j] <= x)
            swap(a[++i], a[j]);
    swap(a[i + 1], a[r]);
    return i + 1;
}

void qsort(vector<int> &a, int l, int r)
{
    if (l < r)
    {
        int p = partition(a, l, r);
        qsort(a, l, p - 1);
        qsort(a, p + 1, r);
    }
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n = (argc > 1) ? atoi(argv[1]) : 100000; // size from argv
    vector<int> a(n);
    iota(a.begin(), a.end(), 0);

    // random_shuffle is deprecated/removed; use shuffle + mt19937
    mt19937 rng(random_device{}());
    shuffle(a.begin(), a.end(), rng);

    qsort(a, 0, n - 1);

    long long s = 0;
    for (int i = 0; i < n; i += n / 10 + 1)
        s += a[i];
    cout << s << "\n"; // prevent dead-code elimination
    return 0;
}
