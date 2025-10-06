#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int a[MAX_N];
int k[MAX_N];
int b[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data5.in", "w", stdout);
    int N = 100000;
    int Q = 10;
    int K = 100000;

    for (int i = 1; i <= Q; i ++) {
        k[i] = i <= Q * 0.5 ? 3 : 1;
        k[i] = 1;
        K -= k[i];
    }
    while (K --) {
        int i = (rand() << 15 | rand()) % Q + 1;
        while (rand() % 2 == 0) {
            i = (i - 1) / 3 + 1;
        }
        k[i] ++;
    }
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j];
        a[j] = i;
    }

    printf("%d %d\n", N, Q);
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = rand() % 5 + 1;
        if (i > N * 0.50) j = i - 1 - rand() % 5;
        if (i > N * 0.75) j = (rand() << 15 | rand()) % (i - 1) + 1;
        printf("%d %d\n", a[i], a[j]);
    }
    for (int i = 1; i <= Q; i ++) {
        int m = (rand() << 15 | rand()) % min(300, k[i]) + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        printf("%d %d %d ", k[i], m, r);
        for (int j = 1; j <= k[i]; j ++) {
            int x;
            do {
                x = (rand() << 15 | rand()) % N + 1;
            } while (b[x] == i);
            b[x] = i;
            printf("%d%c", x, j < k[i] ? ' ' : '\n');
        }
    }
    return 0;
}