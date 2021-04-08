#include <bits/stdc++.h>

using namespace std;

int main(int argc, char* argv[]) {
    assert(argc == 2);
    int T = atoi(argv[1]);
    srand(T);
    for (int i = 1; i <= 1e9; i += rand());
    char fn[100];
    sprintf(fn, "data/data%d.in", T);
    freopen(fn, "w", stdout);
    int N = 2e7;
    if (T == 2) N = 1e5;
    N -= (rand() << 15 | rand()) % (N / 100);
    int M = (rand() << 15 | rand()) % (N / 3) + N / 2;
    int S = 200;
    int L = 2e5;
    L -= (rand() << 15 | rand()) % (L / 100);
    if (T == 1) L = 2;
    printf("%d %d %d %d\n", N, M, S, L);
    for (int i = 1; i <= S; i ++) {
        int n = (rand() << 15 | rand()) % N + 1;
        int m = (rand() << 15 | rand()) % min(n, M) + 1;
        int k = (rand() << 15 | rand()) % n + 1;
        if (i == 1) n = N, m = M;
        else if (i == 2) n = N;
        else if (i == 3) m = min(n, M);
        else if (i == 4) n = m, k = min(n, k);
        else if (i == 5) m = 1;
        else if (i == 6) n = m = k = 1;
        else if (i == 7) m = k = 1;
        else if (i == 8) k = n;
        else if (i == 9) k = m;
        assert(1 <= m && m <= n && m <= M);
        assert(1 <= k && k <= n);
        printf("%d %d %d\n", n, m, k);
    }
    return 0;
}