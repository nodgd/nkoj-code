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

const int MAX_N = 200000 + 5;

int N, Q;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], siz[MAX_N], dep[MAX_N];
int son[MAX_N], anc[MAX_N], dfn[MAX_N][2], dfn_, id[MAX_N];
int K, p[MAX_N];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    dep[u] = dep[fa] + 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    dfn[u][0] = ++ dfn_;
    id[dfn_] = u;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfn[u][1] = dfn_;
}
inline bool cmp_by_dep(int u, int v) {
    return dep[u] < dep[v];
}
inline int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return dep[u] < dep[v] ? u : v;
}
inline int get_dis(int u, int v) {
    int x = get_lca(u, v);
    return dep[u] + dep[v] - dep[x] * 2;
}
inline int get_dis(int x, int u, int v) {
    return get_dis(x, u) + get_dis(x, v) - get_dis(u, v) >> 1;
}

void solve_one() {
    K = read_int();
    for (int i = 1; i <= K; i ++) {
        p[i] = read_int();
    }
    sort(p + 1, p + 1 + K, cmp_by_dep);
    if (p[K] == 1) {
        printf("YES 1 1\n");
        return;
    }
    int x = p[K], y = p[K], d = 0;
    for (int i = K - 1; i >= 1; i --) {
        int t = get_dis(x, p[i]);
        if (d < t) d = t, y = p[i];
    }
    for (int i = 1; i <= K - 1; i ++) {
        int t = get_dis(p[i], x, y);
        if (t > 1) {
            printf("NO\n");
            return;
        }
    }
    printf("YES %d %d\n", x, y);
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (; Q --; solve_one());
    return 0;
}