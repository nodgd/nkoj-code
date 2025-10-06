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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 500000 + 5;
const int INF32 = 1e9;

int N, Q;
int trs[MAX_N], trb[MAX_N], val[MAX_N];
int hei[MAX_N], son[MAX_N];
int qd[MAX_N], qnext[MAX_N], qlast[MAX_N], ans[MAX_N];

struct Matrix {
    int a, b, c, d;
    Matrix() : a(0), b(-INF32), c(-INF32), d(0) {}
    Matrix(int a_, int b_, int c_, int d_) : a(a_), b(b_), c(c_), d(d_) {}
    void operator *= (const Matrix v) {
        int a_ = max(a + v.a, b + v.c);
        int b_ = max(a + v.b, b + v.d);
        int c_ = max(c + v.a, d + v.c);
        int d_ = max(c + v.b, d + v.d);
        a = a_, b = b_, c = c_, d = d_;
    }
    Matrix core() const {
        int f0 = max(a, c), f1 = max(b, d);
        return Matrix(max(f0, f1), -INF32, -INF32, f0);
    }
} node_[MAX_N << 1], *node_h = node_, tmp[MAX_N], *ptmp;

#define mid (l + r >> 1)
struct Segment {
    Matrix *node;
    void pushdown(int l, int r) {
        int i = l + r | l != r;
        node[l + mid | l != mid] *= node[i];
        node[mid + 1 + r | mid + 1 != r] *= node[i];
        node[i] = Matrix(0, -INF32, -INF32, 0);
    }
    void modify(int l, int r, int ml, int mr, const Matrix &mt) {
        if (ml <= l && r <= mr) return node[l + r | l != r] *= mt;
        pushdown(l, r);
        if (ml <= mid) modify(l, mid, ml, mr, mt);
        if (mid < mr) modify(mid + 1, r, ml, mr, mt);
    }
    void dump(int l, int r, int dl, int dr, Matrix *&dst) {
        if (l == r) return (void)(*dst ++ = node[l << 1]);
        pushdown(l, r);
        if (dl <= mid) dump(l, mid, dl, dr, dst);
        if (mid < dr) dump(mid + 1, r, dl, dr, dst);
    }
    void join(int l, int r, int jl, int jr, Matrix *&dst) {
        if (l == r) return (void)(node[l << 1] *= dst[0].core(), dst ++);
        pushdown(l, r);
        if (jl <= mid) join(l, mid, jl, jr, dst);
        if (mid < jr) join(mid + 1, r, jl, jr, dst);
    }
} seg[MAX_N];

void dfs1(int u) {
    for (int v = trs[u]; v; v = trb[v]) {
        dfs1(v);
        if (hei[u] <= hei[v]) hei[u] = hei[son[u] = v] + 1;
    }
}
void dfs2(int u, int anc) {
    if (u == anc) seg[u].node = node_h, node_h += hei[u] << 1 | 1;
    if (son[u]) dfs2(son[u], anc);
    seg[anc].modify(0, hei[anc], 0, hei[u], Matrix(0, val[u], 0, -INF32));
    for (int v = trs[u]; v; v = trb[v]) {
        if (v != son[u])  {
            dfs2(v, v);
            seg[v].dump(0, hei[v], 0, hei[v], ptmp = tmp);
            seg[anc].join(0, hei[anc], hei[u] - hei[v] - 1, hei[u] - 1, ptmp = tmp);
            if (hei[u] - hei[v] - 1) seg[anc].modify(0, hei[anc], 0, hei[u] - hei[v] - 2, tmp[0].core());
        }
    }
    for (int i = qlast[u]; i; i = qnext[i]) {
        seg[anc].dump(0, hei[anc], hei[u] - qd[i], hei[u] - qd[i], ptmp = tmp);
        ans[i] = max(max(tmp[0].a, tmp[0].b), max(tmp[0].c, tmp[0].d));
    }
}
int main() {
    N = read_int(), Q = read_int();
    for (int i = 2, j; i <= N; i ++) trb[i] = trs[j = read_int()], trs[j] = i;
    for (int i = 1; i <= N; i ++) val[i] = read_int();
    for (int i = 1, x; i <= Q; i ++) x = read_int(), qd[i] = read_int(), qnext[i] = qlast[x], qlast[x] = i;
    dfs1(1), dfs2(1, 1);
    for (int i = 1; i <= Q; i ++) write_int(ans[i]), write_char('\n');
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}