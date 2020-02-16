#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;

int vis[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    // freopen("data/data17.in", "w", stdout);
    int N = 5;
    int M = min(N * (N - 1) >> 1, 100000);
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            if (rand() & 1) {
                printf("%d %d\n", i, j);
            } else {
                printf("%d %d\n", j, i);
            }
        }
    }
    // while (M) {
    //     int m = rand() % 20 + 1;
    //     m = min(m, M);
    //     int x = (rand() << 15 | rand()) % N + 1;
    //     while (vis[x] || x <= m) {
    //         x = (rand() << 15 | rand()) % N + 1;
    //     }

    //     for (int i = 1; i <= m; i ++) {
    //         printf("%d %d\n", x - i, x);
    //     }

    //     vis[x] = 1;
    //     M -= m;
    // }
    return 0;
}