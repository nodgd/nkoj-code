/*
把修改存下来，每次查询时，先暴力筛选出相关的修改，然后再时间轴前缀和上直接查询
空间O(n)时间O(nq)，筛选常数较大，查询常数较小
*/
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 300000 + 5;
const i64 INF64 = 1e18;

int N, Q;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int LG, fa[MAX_N][22], dep[MAX_N], dfn[MAX_N][2], dfn_;
struct Modify {
    int u, v, lca, x;
} mdf[MAX_N];
int K;
i64 bv[MAX_N];

void dfs_init(int u, int fa_) {
    fa[u][0] = fa_;
    for (int j = 1; ; j ++) {
        fa[u][j] = fa[fa[u][j - 1]][j - 1];
        if (!fa[u][j]) break;
        LG = max(LG, j);
    }
    dep[u] = dep[fa_] + 1, dfn[u][0] = ++ dfn_;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa_) {
            dfs_init(v, u);
        }
    }
    dfn[u][1] = dfn_;
}
int get_lca(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    for (int j = LG, d = dep[u] - dep[v]; j >= 0; j --) {
        if (d >> j & 1) {
            u = fa[u][j];
        }
    }
    if (u == v) return u;
    for (int j = LG; j >= 0; j --) {
        if (fa[u][j] != fa[v][j]) {
            u = fa[u][j];
            v = fa[v][j];
        }
    }
    return fa[u][0];
}
inline bool check_anc(int u, int v) {
    return dfn[u][0] <= dfn[v][0] && dfn[v][0] <= dfn[u][1];
}
inline bool check(const Modify &m, int x) {
    return check_anc(m.lca, x) && (check_anc(x, m.u) || check_anc(x, m.v));
}

int main() {
    scanf("%d%d", &N, &Q);
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_init(1, 0);
    for (int i = 1; i <= Q; i ++) {
        int op;
        scanf("%d", &op);
        if (op == 1 || op == 2) {
            Modify &m = mdf[i];
            scanf("%d%d%d", &m.u, &m.v, &m.x);
            m.lca = get_lca(m.u, m.v);
            if (op == 2) m.x *= -1;
        } else {
            int u;
            i64 y;
            scanf("%d%lld", &u, &y);
            bv[K = 0] = 0;
            for (int j = 1; j < i; j ++) {
                if (!mdf[j].x || !check(mdf[j], u)) continue;
                K ++, bv[K] = bv[K - 1] + mdf[j].x;
            }
            i64 base = bv[K] - y;

            // printf("[u=%d, y=%lld]  base=%lld\n", u, y, base);
            // printf("bv=");
            // for (int j = 0; j <= K; j ++) {
            //     printf("%lld%c", bv[j], j < K ? ',' : '\n');
            // }

            int p = -1, pp = -1;
            i64 m = -INF64, mm = -INF64;
            for (int j = K; j >= 0; j --) {
                m = max(m, bv[j]);
                if (bv[j] <= base) {
                    p = j;
                    break;
                }
            }
            i64 s_min = m - base, s_max;
            if (p == -1) {
                printf("-1\n");
            } else if (bv[p] < base) {
                printf("[%lld,%lld]\n", s_min, s_min);
            } else {
                for (int j = p; j >= 0; j --) {
                    mm = max(mm, bv[j]);
                    if (bv[j] < base) {
                        pp = j;
                        break;
                    }
                }
                if (pp == -1) {
                    printf("[%lld,inf]\n", s_min);
                } else if (mm < m) {
                    printf("[%lld,%lld]\n", s_min, s_min);
                } else {
                    s_max = mm - base;
                    printf("[%lld,%lld]\n", s_min, s_max);
                }
            }
            /*
            if (s_min == 144886705ll) {
                printf("query: u=%d, y=%lld\n", u, y);
                printf("base=%lld  K=%d\n", base, K);
                printf("bv=");
                for (int j = 0; j <= K; j ++) {
                    printf("%lld,", bv[j]);
                }
                printf("\n");
                exit(0);
            }
            */
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}