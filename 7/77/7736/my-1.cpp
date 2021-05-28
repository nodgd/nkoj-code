#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, M, Q;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int siz[MAX_N], dfn[MAX_N], dfn_;
int a[MAX_N];

void dfs(int u, int fa) {
    siz[u] = 1, dfn[u] = ++ dfn_;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs(v, u), siz[u] += siz[v];
        }
    }
}

int main() {
    scanf("%d%d%d", &N, &M, &Q);
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs(1, 0);
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        int K, l, r, vl = N + 1, vr = 0;
        long long ans = 0;
        scanf("%d", &K);
        // printf("K=%d\n", K);
        for (int k = 1; k <= K; k ++) {
            scanf("%d%d", &l, &r);
            // printf("    l=%d,r=%d\n", l, r);
            for (int j = l, x; x = a[j], j <= r; j ++) {
                vl = min(vl, dfn[x]);
                vr = max(vr, dfn[x]);
                ans += vl == dfn[x] && vr - vl + 1 <= siz[x];
                // printf("        x=%d ans=%lld\n", x, ans);
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}