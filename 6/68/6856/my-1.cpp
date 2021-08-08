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

const int MAX_N = 100000 + 5;
const int P = 1000000007;

int N, Q;
int E, elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], siz[MAX_N], dep[MAX_N];
int son[MAX_N], anc[MAX_N], dfn[MAX_N], dfn_;
int K, R, M, ver[MAX_N], dis[MAX_N];
int c[MAX_N], f[MAX_N];

void dfs_tcp_1(int u, int fa) {
    siz[u] = 1, fath[u] = fa, dep[u] = dep[fa] + 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_, dfn[u] = ++ dfn_;
    if (son[u]) dfs_tcp_2(son[u], anc_);
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}
int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return dep[u] < dep[v] ? u : v;
}
int get_dis(int u, int v) {
    return dep[u] + dep[v] - dep[get_lca(u, v)] * 2 + 1;
}
bool cmp_by_dis(int i, int j) {
    return dis[i] < dis[j];
}
void bit__modify(int mp, int mv) {
    for (int i = mp; i <= N; i += i & -i) c[i] += mv;
}
int bit__query(int ql, int qr) {
    int res = 0;
    for (int i = qr; i >= 1; i -= i & -i) res += c[i];
    for (int i = ql - 1; i >= 1; i -= i & -i) res -= c[i];
    return res;
}
void tcp_modify(int u, int mv) {
    bit__modify(dfn[u], mv);
}
int tcp_query(int u, int v) {
    int res = 0;
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] < dep[anc[v]]) swap(u, v);
        res += bit__query(dfn[anc[u]], dfn[u]);
        u = fath[anc[u]];
    }
    if (dep[u] < dep[v]) swap(u, v);
    res += bit__query(dfn[v], dfn[u]);
    return res;
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (; Q --; ) {
        K = read_int(), M = read_int(), R = read_int();
        for (int i = 1; i <= K; i ++) {
            ver[i] = read_int();
            dis[ver[i]] = get_dis(ver[i], R);
            tcp_modify(ver[i], 1);
        }
        sort(ver + 1, ver + 1 + K, cmp_by_dis);
        for (int j = 1; j <= M; j ++) f[j] = 0;
        f[0] = 1;
        for (int i = 1; i <= K; i ++) {
            int u = ver[i], cnt = tcp_query(u, R);
            for (int j = M; j >= cnt; j --) {
                f[j] = (f[j - 1] + f[j] * (j - cnt + 1ll)) % P;
            }
            for (int j = cnt - 1; j >= 0; j --) f[j] = 0;
        }
        for (int j = 1; j <= M; j ++) {
            f[j] += f[j - 1], f[j] -= f[j] >= P ? P : 0;
        }
        printf("%d\n", f[M]);
        for (int i = 1; i <= K; i ++) {
            tcp_modify(ver[i], -1);
        }
    }
    return 0;
}