#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    long long N = 1e18;
    long long M = 1000000;
    N -= (rand() << 15 | rand()) % (N / 3) + 1;
    M -= (rand() << 15 | rand()) % (M / 3) + 1;
    printf("%lld %lld\n", N, M);
    return 0;
}