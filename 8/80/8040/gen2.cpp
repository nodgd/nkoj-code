#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 1e5;
    N -= (rand() << 15 | rand()) % (N / 100);
    int M = (rand() << 15 | rand()) % (N / 3) + N / 2;
    int S = 200;
    int L = 2e5;
    L -= (rand() << 15 | rand()) % (L / 100);
    printf("%d %d %d %d\n", N, M, S, L);
    for (int i = 1; i <= S; i ++) {
        int n = (rand() << 15 | rand()) % N + 1;
        int m = (rand() << 15 | rand()) % min(n, M) + 1;
        int k = (rand() << 15 | rand()) % n + 1;
        printf("%d %d %d\n", n, m, k);
    }
    return 0;
}