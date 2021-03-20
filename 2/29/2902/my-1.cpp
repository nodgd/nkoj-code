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

typedef double f64;

const int MAX_N = 100000 + 5;

int N, M, Ex, Ey, Q;
int sx[MAX_N], sy[MAX_N], sxx[MAX_N], syy[MAX_N], sxy[MAX_N];
int E, ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], dep[MAX_N], siz[MAX_N], son[MAX_N], anc[MAX_N];
int qn, qx, qy, qxx, qyy, qxy;

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

inline void add_edge(int x, int y) {
    ey[++ E] = y, enext[E] = elast[x], elast[x] = E;
    ey[++ E] = x, enext[E] = elast[y], elast[y] = E;
}
void dfs_tcp_1(int u, int fa) {
    sxx[u] = sxx[fa] + sx[u] * sx[u];
    syy[u] = syy[fa] + sy[u] * sy[u];
    sxy[u] = sxy[fa] + sx[u] * sy[u];
    sx[u] += sx[fa], sy[u] += sy[fa];
    fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1;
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
    if (son[u]) dfs_tcp_2(son[u], anc_);
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u] && v != son[u]) {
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
void query_chain(int u, int v) {
    int w = get_lca(u, v);
    qn += dep[u] + dep[v] - dep[w] - dep[fath[w]];
    qx += sx[u] + sx[v] - sx[w] - sx[fath[w]];
    qy += sy[u] + sy[v] - sy[w] - sy[fath[w]];
    qxx += sxx[u] + sxx[v] - sxx[w] - sxx[fath[w]];
    qyy += syy[u] + syy[v] - syy[w] - syy[fath[w]];
    qxy += sxy[u] + sxy[v] - sxy[w] - sxy[fath[w]];
}
f64 query_calcul() {
    f64 u = qxx - 1.0 * qx * qx / qn;
    f64 v = qyy - 1.0 * qy * qy / qn;
    f64 w = qxy - 1.0 * qx * qy / qn;
    return (u + v) * 0.5 - sqrt((u - v) * (u - v) * 0.25 + w * w);
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        sx[i] = read_int(), sy[i] = read_int();
        fath[i] = i;
    }
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int();
        int fx = get_fath(x), fy = get_fath(y);
        if (fx != fy) {
            fath[fx] = fy;
            add_edge(x, y);
        } else {
            Ex = x, Ey = y;
        }
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int x = read_int(), y = read_int();

        qn = qx = qy = qxx = qyy = qxy = 0;
        query_chain(x, y);
        f64 ans = query_calcul();

        qn = qx = qy = qxx = qyy = qxy = 0;
        query_chain(x, Ex), query_chain(y, Ey);
        ans = min(ans, query_calcul());

        qn = qx = qy = qxx = qyy = qxy = 0;
        query_chain(x, Ey), query_chain(y, Ex);
        ans = min(ans, query_calcul());

        printf("%.10lf\n", ans);
    }
    return 0;
}