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

typedef long long i64;

const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;
const i64 INF64 = 1e18;

int N, M;
int elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];

int fath[MAX_N], siz[MAX_N], depth[MAX_N];
int son[MAX_N], anc[MAX_N], btm[MAX_N];
int dfn[MAX_N], dfn_, tid[MAX_N];
void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    depth[u] = depth[fa] + 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    dfn[u] = ++ dfn_;
    tid[dfn_] = u;
    btm[u] = u;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
        btm[u] = btm[son[u]];
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}

i64 w[MAX_N], f[MAX_N], F[MAX_N];
void dp_init(int u) {
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fath[u] && v != son[u]) {
            dp_init(v);
            f[u] += F[v];
        }
    }
    if (son[u]) {
        dp_init(son[u]);
        F[u] = min(F[son[u]] + f[u], w[u]);
    } else {
        f[u] = INF64;
        F[u] = w[u];
    }
}

struct Matrix {
    i64 a, b;
    void init(int u) {
        a = f[u];
        b = w[u];
    }
} node[MAX_SEG], qres;
Matrix operator * (const Matrix &a, const Matrix &b) {
    Matrix c;
    c.a = min(a.a + b.a, INF64);
    c.b = min(b.b + a.a, a.b);
    return c;
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].init(tid[l]);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        node[i] = node[i << 1] * node[i << 1 | 1];
    }
}
void segment_modify(int i, int l, int r, int pos) {
    if (l == r) {
        node[i].init(tid[l]);
        return;
    }
    int mid = l + r >> 1;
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
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
}

void query(int u) {
    qres.a = 0;
    qres.b = INF64;
    segment_query(1, 1, N, dfn[u], dfn[btm[u]]);
}
void modify(int u, int x) {
    w[u] += x;
    while (u) {
        segment_modify(1, 1, N, dfn[u]);
        int t = anc[u], v = fath[t];
        query(t);
        i64 Ft = qres.b;
        if (Ft == F[t]) {
            break;
        }
        f[v] = f[v] - F[t] + Ft;
        F[t] = Ft;
        u = v;
    }
}
int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        w[i] = read_int();
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    dp_init(1);
    segment_build(1, 1, N);
    M = read_int();
    while (M --) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        int k = read_int();
        if (op == 'C') {
            int x = read_int();
            modify(k, x);
        } else {
            query(k);
            printf("%lld\n", qres.b);
        }
    }
    return 0;
}