#include <bits/stdc++.h>

using namespace std;

int c[500005];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data6-5.in", "w", stdout);
    int N = 10;
    int M = 10;
    int K = 100;
    printf("%d %d %d\n", N, M, K);
    for (int i = 1; i <= N; i ++) {
        int x = rand() % 1000 + 1;
        printf("%d%s", x, i < N ? " " : "");
    }
    printf("\n");
    for (int i = 1; i <= M; i ++) {
        int y = (rand() << 15 | rand()) % 100000 + 1;
        printf("%d%s", y, i < M ? " " : "");
    }
    printf("\n");
    for (int i = 1; i < K; i ++) {
        // for (c[i]; rand() % (rand() % 1 + 4); c[i] ++);
        // c[i] = min(100, max(0, c[i] - 3) * 7);
        // c[i] = 100 - c[i];
        c[i] = rand() % 101;
    }
    sort(c + 1, c + K, greater<int>());
    for (int i = 1; i < K; i ++) {
        printf("%d%s", c[i], i < K ? " " : "");
    }
    printf("\n");
    for (int i = 1; i <= K; i ++) {
        int a = (rand() << 15 | rand()) % 100000 + 1;
        int s = rand() % M + 1;
        int z = (rand() << 15 | rand()) % 100000 + 1;
        printf("%d %d %d\n", a, s, z);
    }
    return 0;
}