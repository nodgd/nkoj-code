#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int N, M;
long long dis[MAX_N][MAX_N];

int main() {
    N = 1000;
    M = 1000;
    auto ran = [] (int i, int x) {
        int t = rand() << 15 | rand();
        t = x - t % (x / 10) + 1;
        t /= sqrt(min(i, N - i) + N);
        t = t < 1 ? 1 : t;
        return t;
    };
    for (int i = 0; i <= N; i ++) {
        if (~i & 1) {
            dis[i][0] = i == 0 ? 0 : dis[i - 1][0] + ran(i, 1e5) + 5e7;
            for (int j = 1; j <= M; j ++) {
                dis[i][j] = dis[i][j - 1] + ran(i, 1e5);
            }
        } else {
            dis[i][M] = dis[i - 1][M] + ran(i, 1e5) + 5e7;
            for (int j = M - 1; j >= 0; j --) {
                dis[i][j] = dis[i][j + 1] + ran(i, 1e5);
            }
        }
    }

    freopen("datax.in", "w", stdout);
    printf("%d %d\n", N, M);
    for (int i = 0; i <= N; i ++) {
        for (int j = 0; j < M; j ++) {
            int d = abs(dis[i][j + 1] - dis[i][j]);
            assert(d <= 1e8);
            printf("%d%c", d, j + 1 < M ? ' ' : '\n');
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j <= M; j ++) {
            int d = abs(dis[i + 1][j] - dis[i][j]);
            assert(d <= 1e8);
            printf("%d%c", d, j < M ? ' ' : '\n');
        }
    }
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            int d = abs(dis[i + 1][j + 1] - dis[i][j]);
            assert(d <= 1e8);
            printf("%d%c", d, j + 1 < M ? ' ' : '\n');
        }
    }
    return 0;
}