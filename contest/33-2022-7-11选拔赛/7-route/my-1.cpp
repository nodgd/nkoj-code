#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 200000 + 5;
const int MAX_M = 500000 + 5;

int N, M;
int a[MAX_N], elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_M];
int dfn[MAX_N], low[MAX_N], dfn_;
int st[MAX_N], s_top, ins[MAX_N];
int p[MAX_N << 1], n, q[MAX_N], qh, qt;
i64 ans, f[MAX_N], g[MAX_N], s[MAX_N << 1];

void dfs_tarjan(int u) {
    dfn[u] = low[u] = ++ dfn_;
    st[++ s_top] = u;
    ins[u] = 1;
    g[u] = a[u];
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!dfn[v = e[j].y]) {
            dfs_tarjan(v);
            low[u] = min(low[u], low[v]);
            if (!ins[v]) {
                // printf("g[%d] <- f[%d]: %lld+%d\n", u, v, f[v], a[u]);
                g[u] = max(g[u], f[v] + a[u]);
            }
        } else if (ins[v]) {
            low[u] = min(low[u], dfn[v]);
        } else {
            // printf("g[%d] <- f[%d]: %lld+%d\n", u, v, f[v], a[u]);
            g[u] = max(g[u], f[v] + a[u]);
        }
    }
    if (dfn[u] == low[u]) {
        // printf("u=%d, dfn=low=%d\n", u, dfn[u]);
        n = 0;
        for (int v = 0; p[n] != u; ) {
            p[++ n] = st[s_top --];
            s[n] = s[n - 1] + a[p[n]];
            ins[p[n]] = 0;
        }
        for (int i = 1; i <= n; i ++) {
            // printf("    p[%d]=%d, g=%lld\n", i, p[i], g[p[i]]);
            p[n + i] = p[i];
            s[n + i] = s[n + i - 1] + a[p[i]];
        }
        qh = qt = 0;
        for (int i = 1; i <= n + n; i ++) {
            for (; qh != qt && g[p[q[qh - 1]]] - s[q[qh - 1]] < g[p[i]] - s[i]; qh --);
            q[qh ++] = i;
            if (qh != qt && q[qt] <= i - n) qt ++;
            f[p[i]] = g[p[q[qt]]] - s[q[qt]] + s[i];
            // printf("    i=%d, qh=%d,qt=%d, q[qt]=%d, f[%d]=%lld\n", i, qh, qt, q[qt], p[i], f[p[i]]);
            ans = max(ans, f[p[i]]);
        }
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1, x; i <= M; i ++) {
        scanf("%d%d", &x, &e[i].y);
        e[i].next = elast[x], elast[x] = i;
    }
    for (int i = 1; i <= N; i ++) {
        if (!dfn[i]) {
            dfs_tarjan(i);
        }
    }
    printf("%lld\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}