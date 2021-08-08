#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int T = 1000;
    printf("%d\n", T);
    for (int i = 1; i <= T; i ++) {
        int N, M, K;
        do {
            N = rand() % 500 + 1;
            M = rand() % 1000 + 1;
            K = rand() % 500;
            if (K < M && M <= N + K) break;
        } while (1);
        printf("%d %d %d\n", N, M, K);
    }
    return 0;
}