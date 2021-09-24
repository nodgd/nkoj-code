#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());

    int N = 1;
    i64 S = 1;
    // S = S * (1.0 * rand() / RAND_MAX);
    i64 L = 1e9;
    // i64 L = S / N;
    // L = L * (0.5 + 1.0 * rand() / RAND_MAX);
    int H = 1e9;
    int A = 1e9;
    printf("%d %lld %lld\n", N, S, L);
    for (int i = 1; i <= N; i ++) {
        int h = (rand() << 15 | rand()) % H + 1;
        printf("%d%c", h, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % A + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    return 0;
}