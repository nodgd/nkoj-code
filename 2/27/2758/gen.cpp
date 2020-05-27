#include <bits/stdc++.h>

using namespace std;

int c[1000000 + 5];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data20.in", "w", stdout);
    int N = 100000;
    int K = 100;
    int Z = 10000;
    printf("%d %d\n", N, K);
    for (int i = 1; i <= K; i ++) {
        int j;
        do {
            j = (rand() << 15 | rand()) % N + 1;
        } while (c[j]);
        c[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        if (!c[i]) {
            if (rand() % 10) {
                c[i] = (rand() << 15 | rand()) % max(1, K / 100) + 1;
            } else {
                c[i] = (rand() << 15 | rand()) % K + 1;
            }
        }
        printf("%d%c", c[i] - 1, i < N ? ' ' : '\n');
    }

    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        j = i;
        c[i] = c[j];
        c[j] = i;
    }
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = max(1, i - 1 - rand() % 10);
        if (i > N * 0.50) j = rand() % 3 + 1;
        if (i > N * 0.75) j = (rand() << 15 | rand()) % (i - 1) + 1;
        j = i - 1;
        int z = (rand() << 15 | rand()) % Z + 1;
        z = Z - rand() % 5;
        printf("%d %d %d\n", c[i], c[j], z);
    }
    return 0;
}