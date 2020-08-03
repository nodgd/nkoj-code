#include <bits/stdc++.h>

using namespace std;

int a[1005], dis[1005];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data5.in", "w", stdout);
    int N = 100;
    int M = 500;
    int X = -10000;
    int Y = 10000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        j += j == 1 && i > 1;
        a[i] = a[j];
        a[j] = i;
    }
    for (int i = 1; i <= M; i ++) {
        if (i < N) {
            int x = max(1, i - rand() % 10);
            int y = i + 1;
            int z = (rand() << 15 | rand()) % (Y - X + 1) + X;
            z = z / 10;
            dis[y] = dis[x] + z;
            printf("%d %d %d\n", a[x], a[y], z);
        } else {
            int x = (rand() << 15 | rand()) % N + 1;
            int y = (rand() << 15 | rand()) % (N - 1) + 1;
            y += y >= x;
            int z = dis[y] - dis[x];
            for (; rand() % 3; z ++);
            z = max(X, z);
            // z = min(Y, z);
            printf("%d %d %d\n", a[x], a[y], z);
        }
    }
    return 0;
}