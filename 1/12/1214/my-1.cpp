#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int f[MAX_N][3];

void dp(int u, int fa) {
    f[u][2] = 1e9;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dp(v, u);
            int x = min(f[v][1], f[v][2]);
            int y = min(f[v][0], x);
            f[u][0] += x;
            f[u][1] += y;
            f[u][2] = min(f[u][2], f[v][1] - x);
        }
    }
    f[u][2] += f[u][0];
    f[u][1] += 1;
}

int main() {
    scanf("%d", &N);
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dp(1, 0);
    printf("%d\n", min(f[1][1], f[1][2]));
    return 0;
}