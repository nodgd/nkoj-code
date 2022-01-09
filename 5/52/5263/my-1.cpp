// 上课现场瞎写的
#include <bits/stdc++.h>

using namespace std;

int N, T, K;
int v[205], w[205];
struct State {
    int x[55];
} f[205][5005];
int y[55], z[55];

State merge(State &c, State &a, State &b, int bt) {
    for (int i = 1; i <= K; i ++) {
        y[i] = a.x[i];
        z[i] = b.x[i] + bt;
    }
    for (int i = 1, j = 1, k = 1, t = -1; i <= K && (j <= K || k <= K); i ++) {
        for (; j <= K && y[j] == t; j ++);
        for (; k <= K && z[k] == t; k ++);
        if (j <= K && (k > K || y[j] >= z[k])) {
            t = c.x[i] = y[j ++];
        } else {
            t = c.x[i] = z[k ++];
        }
    }
    return c;
}

int main() {
    scanf("%d%d%d", &N, &T, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &w[i]);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &v[i]);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j <= T; j ++) {
            if (j >= v[i]) {
                merge(f[i][j], f[i - 1][j], f[i - 1][j - v[i]], w[i]);
            } else {
                f[i][j] = f[i - 1][j];
            }
        }
    }
    printf("%d\n", f[N][T].x[K]);
    return 0;
}