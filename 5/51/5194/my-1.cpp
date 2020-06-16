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

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;
const i64 INF_MAT = 1e10 + 1e5;

int N, M;
int a[MAX_N], elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];

int fath[MAX_N], depth[MAX_N], siz[MAX_N];
int son[MAX_N], anc[MAX_N], btm[MAX_N];
int dfn[MAX_N], dfn_, tid[MAX_N];

i64 f[MAX_N][2], F[MAX_N][2];
struct Matrix {
    i64 a, b, c, d;
} node[MAX_SEG], qres;

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    depth[u] = depth[fa] + 1;
    f[u][1] = a[u];
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_tcp_1(v, u);
            f[u][0] += f[v][1];
            f[u][1] += min(f[v][0], f[v][1]);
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
    F[u][0] = f[u][0];
    F[u][1] = f[u][1];
    if (son[u]) {
        f[u][0] -= f[son[u]][1];
        f[u][1] -= min(f[son[u]][0], f[son[u]][1]);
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

inline Matrix operator * (const Matrix &x, const Matrix &y) {
    Matrix z;
    z.a = min(x.a + y.a, x.b + y.c);
    z.b = min(x.a + y.b, x.b + y.d);
    z.c = min(x.c + y.a, x.d + y.c);
    z.d = min(x.c + y.b, x.d + y.d);
    return z;
}
inline void segment_reset(int i, int u) {
    node[i].a = INF_MAT;
    node[i].b = f[u][0];
    node[i].c = f[u][1];
    node[i].d = f[u][1];
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        segment_reset(i, tid[l]);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        node[i] = node[i << 1] * node[i << 1 | 1];
    }
}
void segment_modify(int i, int l, int r, int pos) {
    if (l == r) {
        segment_reset(i, tid[l]);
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
    qres = (Matrix) {0, INF_MAT, INF_MAT, 0};
    segment_query(1, 1, N, dfn[u], dfn[btm[u]]);
}
void modify(int u) {
    while (u) {
        int t = anc[u], v = fath[t];
        segment_modify(1, 1, N, dfn[u]);
        if (v) {
            query(t);
            i64 F0 = min(qres.a, qres.b), F1 = min(qres.c, qres.d);
            if (F[t][0] == F0 && F[t][1] == F1) {
                break;
            }
            f[v][0] = f[v][0] - F[t][1] + F1;
            f[v][1] = f[v][1] - min(F[t][0], F[t][1]) + min(F0, F1);
            F[t][0] = F0;
            F[t][1] = F1;
        }
        u = v;
    }
}
i64 modify_query(int u, int ut, int v, int vt) {
    static i64 tmp[4];
    tmp[0] = f[u][0], tmp[1] = f[u][1];
    f[u][ut ^ 1] = INF_MAT;
    modify(u);
    tmp[2] = f[v][0], tmp[3] = f[v][1];
    f[v][vt ^ 1] = INF_MAT;
    modify(v);
    query(1);
    i64 res = min(min(qres.a, qres.b), min(qres.c, qres.d));
    res = res > INF_MAT ? -1 : res;
    f[v][0] = tmp[2], f[v][1] = tmp[3];
    modify(v);
    f[u][0] = tmp[0], f[u][1] = tmp[1];
    modify(u); 
    return res;
}
int main() {
    N = read_int();
    M = read_int();
    read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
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
    segment_build(1, 1, N);
    while (M --) {
        int u = read_int();
        int ut = read_int();
        int v = read_int();
        int vt = read_int();
        i64 res = modify_query(u, ut, v, vt);
        printf("%lld\n", res);
    }
    return 0;
}