#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int a[MAX_N];
long long b[MAX_N], d[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 100000 - rand() % 10000;
    int M = 100000;
    int Q = 100000;
    int K = 60;
    int n = 59;
    for (int i = 1; i <= n; i ++) {
        for (int j = 0; j < K; j ++) {
            if (rand() % 2) {
                b[i] ^= 1ll << j;
            }
        }
    }
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j];
        a[j] = i;
    }
    for (int i = 1; i <= M; i ++) {
        int x = (rand() << 15 | rand()) % N + 1;
        int y = (rand() << 15 | rand()) % N + 1;
        long long z = 0;
        for (int j = 1; j <= n; j ++) {
            if (rand() % 2) {
                z ^= b[j];
            }
        }
        if (i < N) {
            x = a[i + 1];
            y = a[max(1, i - rand() % 10)];
            for (int j = 0; j < K; j ++) {
                if (rand() % 2) {
                    z ^= 1ll << j;
                }
            }
            d[x] = d[y] ^ z;
        } else {
            z ^= d[x] ^ d[y];
        }
        printf("%d %d %lld\n", x, y, z);
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int x = (rand() << 15 | rand()) % N + 1;
        int y = (rand() << 15 | rand()) % N + 1;
        printf("%d %d\n", x, y);
    }
    return 0;
}