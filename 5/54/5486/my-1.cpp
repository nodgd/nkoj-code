#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

using namespace std;

typedef long long i64;
const int MAX_N = 400000 + 5;

int N, M, C;
int col[MAX_N], c_[MAX_N], cnt[MAX_N];
int elast[MAX_N], ey[MAX_N], enext[MAX_N];
int dfn[MAX_N], low[MAX_N], dfn_, s[MAX_N], s_top;
int K, tbro[MAX_N], tson[MAX_N];
int siz[MAX_N], dep[MAX_N], son[MAX_N];
int dfi[MAX_N][2], dfi_, id[MAX_N];
i64 F0, F, f[MAX_N][2];

void new_dcc(int u, int v) {
    int x = N + ++ K;
    tbro[x] = tson[u], tson[u] = x;
    do u = s[s_top --], tbro[u] = tson[x], tson[x] = u;
    while (u != v);
}
void dfs_tarjan(int u, int jfa) {
    low[u] = dfn[u] = ++ dfn_, s[++ s_top] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (!dfn[v = ey[j]]) {
            dfs_tarjan(v, j);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) new_dcc(u, v);
        } else if (j ^ jfa ^ 1) {
            low[u] = min(low[u], dfn[v]);
        }
    }
}
void dfs_init(int u, int fa) {
    siz[u] = 1, dep[u] = dep[fa] + 1;
    dfi[u][0] = dfi_ + 1;
    if (u <= N) id[++ dfi_] = u;
    for (int v = tson[u]; v; v = tbro[v]) {
        dfs_init(v, u);
        siz[u] += siz[v];
        son[u] = siz[son[u]] < siz[v] ? v : son[u];
    }
    dfi[u][1] = dfi_;
}

void push(int l, int r) {
    for (int i = l; i <= r; i ++) {
        F += cnt[col[id[i]]] ++;
    }
}
void pop(int l, int r) {
    for (int i = l; i <= r; i ++) {
        F -= -- cnt[col[id[i]]];
    }
}
void dfs_solve(int u, int fa, int kp, int ty) {
    for (int v = tson[u]; v; v = tbro[v]) {
        if (v != son[u]) dfs_solve(v, u, 0, ty);
    }
    if (son[u]) dfs_solve(son[u], u, 1, ty);
    for (int v = tson[u]; v; v = tbro[v]) {
        if (v != son[u]) (ty ? pop : push)(dfi[v][0], dfi[v][1]);
    }
    if (u <= N) (ty ? pop : push)(dfi[u][0], dfi[u][0]);
    f[u][ty] = F;
    if (!kp) (ty ? push : pop)(dfi[u][0], dfi[u][1]);
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        c_[i] = col[i] = read_int();
    }
    sort(c_ + 1, c_ + 1 + N);
    C = unique(c_ + 1, c_ + 1 + N) - c_ - 1;
    for (int i = 1; i <= N; i ++) {
        col[i] = lower_bound(c_ + 1, c_ + 1 + N, col[i]) - c_;
    }
    for (int i = 1, j = 2; i <= M; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int x = 1, il = 0; x <= N; x ++, il = dfi_) {
        if (dfn[x]) continue;
        dfs_tarjan(x, 0);
        dfs_init(x, 0);
        dfs_solve(x, 0, 1, 0);
        dfs_solve(x, 0, 1, 1);
        F0 -= f[x][0];
        for (int i = il + 1, u; i <= dfi_; i ++) {
            for (int v = tson[u = id[i]]; v; v = tbro[v]) {
                f[u][1] += f[v][0];
            }
            f[u][1] = f[x][0] - f[u][1];
        }
    }
    push(1, N), F0 += F;
    for (int u = 1; u <= N; u ++) {
        printf("%lld\n", F0 + f[u][1]);
    }
    return 0;
}