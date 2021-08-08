#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 500000 + 5;
const i64 INF64 = 1e18;

int N;
int a[MAX_N], siz[MAX_N];
int n, son[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
i64 f[MAX_N][2];

void dfs_solve(int u, int fa) {
    siz[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_solve(v, u);
            siz[u] += siz[v];
        }
    }
    n = 0;
    for (int j = elast[u]; j; j = enext[j]) {
        if (ey[j] != fa) {
            son[++ n] = ey[j];
        }
    }
    sort(son + 1, son + 1 + n);
    f[u][0] = f[u][1] = INF64;
    do {
        i64 fu0 = 0, fu1 = 0;
        for (int j = 1, k = 1; j <= n; j ++) {
            fu0 += f[son[j]][k];
            fu1 += f[son[j]][k ^ 1];
            k ^= siz[son[j]] & 1;
        }
        f[u][0] = min(f[u][0], fu0);
        f[u][1] = min(f[u][1], fu1);

    } while (next_permutation(son + 1, son + 1 + n));
    f[u][0] += a[u];
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_solve(1, 0);
    printf("%lld\n", f[1][0]);
    return 0;
}