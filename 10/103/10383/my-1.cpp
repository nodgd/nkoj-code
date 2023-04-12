#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 5000 + 5;
const i64 INF64 = 1e18;

int N, S;
int aw[MAX_N], ap[MAX_N], go[MAX_N];
int R, rv[MAX_N], rk[MAX_N];
vector<int> son[MAX_N];
i64 f[MAX_N][MAX_N], g[MAX_N][3];

void init_ring() {
    int x = S;
    for (int i = 1; i <= N << 1; i ++) {
        rk[x] ++;
        x = go[x];
    }
    for (int i = 1; i <= N; i ++) {
        rk[i] = rk[i] >= 2;
        R += rk[i];
    }
    for (int i = 1; i <= N; i ++) {
        if (!rk[i]) {
            son[go[i]].push_back(i);
        }
    }
    if (rk[S]) {
        x = S;
        for (int i = R; i >= 1; i --) {
            x = go[x];
            rv[i] = x;
            rk[x] = i;
        }
    }
}
void dp(int u) {
    for (int v: son[u]) {
        dp(v);
    }
    for (int v: son[u]) {
        i64 t = -INF64;
        for (int k = 0; k <= N; k ++) {
            t = max(t, f[v][k]);
            f[u][k] += t;
        }
    }
    for (int k = 0; k <= N; k ++) {
        f[u][k] += (k & 1) * aw[u];
        f[u][k] -= 1ll * (k - (u == S)) * ap[u];
    }
    if (u == S) {
        f[u][0] = -INF64;
    }
}

int main() {
    scanf("%d%d", &N, &S);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &aw[i]);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &ap[i]);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &go[i]);
    }

    init_ring();
    i64 ans = aw[S];
    if (!rk[S]) {
        dp(S);
        for (int k = 1; k <= 2; k ++) {
            ans = max(ans, f[S][k]);
        }
    } else if (R == 2) {
        dp(rv[1]);
        dp(rv[2]);
        ans = f[rv[1]][1] + max(f[rv[2]][0], f[rv[2]][1]);
        ans = max(ans, f[rv[1]][2]);
    } else {
        for (int i = 1; i <= R; i ++) {
            dp(rv[i]);
        }
        for (int k = 1; k <= N; k ++) {
            g[1][0] = f[rv[1]][k];
            g[1][1] = -INF64;
            g[1][2] = -INF64;
            for (int i = 2; i <= R; i ++) {
                if (k >= 2) {
                    g[i][2] = max(max(g[i - 1][0], g[i - 1][1]), g[i - 1][2]) + f[rv[i]][k - 2];
                }
                g[i][1] = max(g[i - 1][0], g[i - 1][1]) + f[rv[i]][k - 1];
                g[i][0] = g[i - 1][0] + f[rv[i]][k];
            }
            if (k >= 2) {
                ans = max(ans, g[R][2]);
            }
            ans = max(ans, g[R][1]);
            ans = max(ans, g[R][0]);
        }
    }
    printf("%lld\n", ans);
    return 0;
}