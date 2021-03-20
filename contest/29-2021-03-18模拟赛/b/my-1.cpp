#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;
const int P = 998244353;

int N, ans;
int tson[MAX_N], tbro[MAX_N];
int deg[MAX_N], f[MAX_N][3];
int inv[MAX_N];

void dfs_dp(int u) {
    f[u][0] = 1;
    int p = (deg[u] - 1ll + P) * inv[deg[u]] % P;
    int q = (deg[u] - 2ll + P) * inv[deg[u]] % P;
    int g[3] = {0, 0, 0};
    for (int v = tson[u]; v; v = tbro[v]) {
        dfs_dp(v);
        ans = (ans 
            + 1ll * g[2] * f[v][0] + 2ll * g[1] * f[v][1] + 1ll * g[0] * f[v][2]
            +(2ll * g[1] * f[v][0] + 2ll * g[0] * f[v][1] + 1ll * g[0] * f[v][0]) % P * q
        ) % P;
        // printf("    u=%d, v=%d, g=%d,%d,%d, ans=%d\n", u, v, g[0], g[1], g[2], ans);
        g[2] = (1ll * g[2] + f[v][2] + 2ll * f[v][1] + f[v][0]) % P;
        g[1] = (1ll * g[1] + f[v][1] + f[v][0]) % P;
        g[0] += f[v][0];
        f[u][2] = (f[u][2] + f[v][2] + 2ll * p * f[v][1] + 1ll * p * f[v][0]) % P;
        f[u][1] = (f[u][1] + f[v][1] + 1ll * p * f[v][0]) % P;
        f[u][0] += f[v][0];
    }
    ans += f[u][2], ans -= ans >= P ? P : 0;
    // printf("u=%d, f=%d,%d,%d, ans=%d\n", u, f[u][0], f[u][1], f[u][2], ans);
}

int main() {
    scanf("%d", &N);
    inv[1] = 1;
    for (int i = 2, fa; i <= N; i ++) {
        scanf("%d", &fa), deg[fa] ++;
        tbro[i] = tson[fa], tson[fa] = i;
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    dfs_dp(1);
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d, ans=%d\n", clock(), ans);
    return 0;
}