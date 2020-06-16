//DDP priority_queue
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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
inline i64 read_i64() {
    i64 x = 0;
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
const i64 INF64 = 1e18 + 1e9;

int N, Q;
i64 W, lastans;

int E, elast[MAX_N];
struct Edge {
    int y, next;
    i64 z;
} e[MAX_N << 1];
inline void add_edge(int x, int y, i64 z) {
    e[E].y = y;
    e[E].z = z;
    e[E].next = elast[x];
    elast[x] = E ++;
}

int fath[MAX_N], depth[MAX_N], siz[MAX_N];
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

i64 wf[MAX_N], f[MAX_N][2], F[MAX_N][2];
struct PriorityQueue {
    priority_queue<i64> a, d;
    i64 top() {
        for (; d.size() && a.top() == d.top(); a.pop(), d.pop());
        return a.size() ? a.top() : 0;
    }
    i64 top2() {
        for (; d.size() && a.top() == d.top(); a.pop(), d.pop());
        if (a.size() == 0) {
            return 0;
        } else if (a.size() == 1) {
            return a.top();
        } else {
            i64 t1 = a.top();
            a.pop();
            i64 t2 = top();
            a.push(t1);
            return t1 + t2;
        }
    }
} fq[MAX_N][2];
void dp_init(int u) {
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fath[u]) {
            wf[v] = e[j].z;
            if (v != son[u]) {
                dp_init(v);
                i64 tmp = F[v][0] + wf[v];
                fq[u][0].a.push(tmp);
                fq[u][1].a.push(F[v][1]);
                f[u][1] = max(f[u][1], F[v][1]);
                f[u][1] = max(f[u][1], f[u][0] + tmp);
                f[u][0] = max(f[u][0], tmp);
            }
        }
    }
    int s = son[u];
    if (s) {
        dp_init(s);
        i64 tmp = F[s][0] + wf[s];
        F[u][0] = max(tmp, f[u][0]);
        F[u][1] = max(F[s][1], max(tmp + f[u][0], f[u][1]));
    }
}

struct Matrix {
    i64 a, b, c, d;
} node[MAX_SEG], qres;
Matrix operator * (const Matrix &x, const Matrix &y) {
    Matrix z;
    z.a = x.a + y.a;
    z.b = max(x.a + y.b, x.b);
    z.c = max(x.c + y.a, y.c);
    z.d = max(x.c + y.b, max(x.d, y.d));
    return z;
}
void segment_reset(int i, int u) {
    node[i].a = wf[son[u]];
    node[i].b = f[u][0];
    node[i].c = wf[son[u]] + f[u][0];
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
    qres = (Matrix) {0, 0, 0, 0};
    segment_query(1, 1, N, dfn[u], dfn[btm[u]]);
}
i64 modify_query(int k, i64 w) {
    int x = e[k << 1].y, y = e[k << 1 | 1].y;
    e[k << 1].z = e[k << 1 | 1].z = w;
    swap(x, x != fath[y] ? y : x);
    if (y != son[x]) {
        fq[x][0].d.push(F[y][0] + wf[y]);
        fq[x][0].a.push(F[y][0] + w);
        f[x][0] = fq[x][0].top();
        f[x][1] = max(fq[x][0].top2(), fq[x][1].top());
    }
    wf[y] = w;
    for (int u = x; u;) {
        segment_modify(1, 1, N, dfn[u]);
        int t = anc[u], v = fath[t];
        if (v) {
            query(t);
            i64 F0 = max(qres.a, qres.b), F1 = max(qres.c, qres.d);
            fq[v][0].d.push(F[t][0] + wf[t]);
            fq[v][0].a.push(F0 + wf[t]);
            fq[v][1].d.push(F[t][1]);
            fq[v][1].a.push(F1);
            F[t][0] = F0;
            F[t][1] = F1;
            f[v][0] = fq[v][0].top();
            f[v][1] = max(fq[v][0].top2(), fq[v][1].top());
        }
        u = v;
    }
    query(1);
    return max(qres.c, qres.d);
}
int main() {
    N = read_int();
    Q = read_int();
    W = read_i64();
    E = 2;
    for (int i = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        i64 z = read_i64();
        add_edge(x, y, z);
        add_edge(y, x, z);
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    dp_init(1);
    segment_build(1, 1, N);
    while (Q --) {
        int k = read_int();
        i64 w = read_i64();
        k = (k + lastans) % (N - 1) + 1;
        w = (w + lastans) % W;
        lastans = modify_query(k, w);
        printf("%lld\n", lastans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}