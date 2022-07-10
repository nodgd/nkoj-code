#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;
const int L = 10;

int N, Q;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int LG, fa[MAX_N][22], dep[MAX_N], d[MAX_N];
int n, pth[20], n_, pth_[20];

void dfs_init(int u, int fa_) {
    fa[u][0] = fa_;
    dep[u] = dep[fa_] + 1;
    for (int j = 1; ; j ++) {
        fa[u][j] = fa[fa[u][j - 1]][j - 1];
        if (!fa[u][j]) break;
        LG = max(LG, j);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        if (ey[j] != fa_) {
            dfs_init(ey[j], u);
        }
    }
}
int get_lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int j = LG, t = dep[x] - dep[y]; j >= 0; j --) {
        if (t >> j & 1) {
            x = fa[x][j];
        }
    }
    if (x == y) return x;
    for (int j = LG; j >= 0; j --) {
        if (fa[x][j] != fa[y][j]) {
            x = fa[x][j], y = fa[y][j];
        }
    }
    return fa[x][0];
}
int get_anc(int x, int d) {
    if (dep[x] <= d) return x;
    for (int j = LG, t = dep[x] - d; j >= 0; j --) {
        if (t >> j & 1) {
            x = fa[x][j];
        }
    }
    return x;
}
void get_path(int x, int y) {
    n = n_ = 0;
    int z = get_lca(x, y);
    for (; n < L && y != z; y = fa[y][0]) {
        pth[++ n] = y;
    }
    if (n < L) {
        if (dep[x] > dep[z] + L - n) {
            x = get_anc(x, dep[z] + L - n);
        }
        for (; x != z; x = fa[x][0]) {
            pth_[++ n_] = x;
        }
    }
    pth[++ n] = y;
    for (; n_; n_ --) {
        pth[++ n] = pth_[n_];
    }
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
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &d[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        int x, y, s;
        scanf("%d%d%d", &x, &y, &s);
        get_path(x, y);
        for (int j = n; j >= 1; j --) {
            s = max(s + d[pth[j]], 0);
            if (j > 1) s = sqrt(s);
        }
        printf("%lld\n", s);
    }
    return 0;
}