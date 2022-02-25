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
const int MAX_SEG = 1 << 18 | 5;
const int INF32 = 1e9;

int N, M;
int a[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], siz[MAX_N], dep[MAX_N];
int son[MAX_N], anc[MAX_N], gson[MAX_N];
int dfn[MAX_N], id[MAX_N], dfn_;
int f[MAX_N][2], g[MAX_N][2];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_, id[dfn[u] = ++ dfn_] = u;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
        gson[u] = gson[son[u]];
    } else {
        gson[u] = u;
    }
    g[u][0] = 0, g[u][1] = a[u];
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
            g[u][0] += max(f[v][0], f[v][1]);
            g[u][1] += f[v][0];
        }
    }
    f[u][0] = max(f[son[u]][0], f[son[u]][1]) + g[u][0];
    f[u][1] = f[son[u]][0] + g[u][1];
}

struct Matrix {
    int a, b, c, d;
    Matrix() {}
    Matrix(int a_, int b_, int c_, int d_) : a(a_), b(b_), c(c_), d(d_) {}
    static Matrix I;
};
Matrix operator * (const Matrix &a, const Matrix &b) {
    return Matrix(
        max(a.a + b.a, a.b + b.c),
        max(a.a + b.b, a.b + b.d),
        max(a.c + b.a, a.d + b.c),
        max(a.c + b.b, a.d + b.d)
    );
}
Matrix Matrix::I(0, -INF32, -INF32, 0);
Matrix node[MAX_SEG], qres;

#define mid (l + r >> 1)
void segment_build(int i, int l, int r) {
    if (l == r) {
        int u = id[l];
        node[i] = Matrix(g[u][0], g[u][0], g[u][1], -INF32);
    } else {
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        node[i] = node[i << 1] * node[i << 1 | 1];
    }
}
void segment_modify(int i, int l, int r, int pos) {
    if (l == r) {
        int u = id[l];
        node[i] = Matrix(g[u][0], g[u][0], g[u][1], -INF32);
        return;
    }
    if (pos <= mid) {
        segment_modify(i << 1, l, mid, pos);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, pos);
    }
    node[i] = node[i << 1] * node[i << 1 | 1];
}
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        qres = qres * node[i];
        return;
    }
    if (ql <= mid) {
        segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid < qr) {
        segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
}
#undef mid

void query(int u) {
    qres = Matrix::I;
    segment_query(1, 1, N, dfn[u], dfn[gson[u]]);
    f[u][0] = max(qres.a, qres.b);
    f[u][1] = max(qres.c, qres.d);
}
void modify(int u, int val) {
    g[u][1] += val - a[u];
    a[u] = val;
    for (int v; u; u = v) {
        segment_modify(1, 1, N, dfn[u]);
        u = anc[u], v = fath[u];
        if (v) {
            g[v][0] -= max(f[u][0], f[u][1]);
            g[v][1] -= f[u][0];
            query(u);
            g[v][0] += max(f[u][0], f[u][1]);
            g[v][1] += f[u][0];
        }
    }
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1, j = 2; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    segment_build(1, 1, N);
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int();
        modify(x, y);
        query(1);
        printf("%d\n", max(f[1][0], f[1][1]));
    }
    return 0;
}