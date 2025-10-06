#include <cstdio>
#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops,fast-math")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4.1,sse4.2,avx,popcnt,tune=native")
#include <immintrin.h>
#include <emmintrin.h>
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
int hei[MAX_N], son[MAX_N], anc[MAX_N], seg[MAX_N], seg_;
int qd[MAX_N], qnext[MAX_N], qlast[MAX_N], ans[MAX_N];
int f_[MAX_N][2], (*f)[2];

struct Matrix {
    int a, b, c, d;
    bool _;
    Matrix() : a(0), b(-INF32), c(-INF32), d(0), _(0) {}
    Matrix(int a_, int b_, int c_, int d_) : a(a_), b(b_), c(c_), d(d_), _(1) {}
    void operator *= (const Matrix &v) {
        int a_ = max(a + v.a, b + v.c);
        int b_ = max(a + v.b, b + v.d);
        int c_ = max(c + v.a, d + v.c);
        int d_ = max(c + v.b, d + v.d);
        a = a_, b = b_, c = c_, d = d_, _ = 1;
    }
    void dump(int f[2]) const {
        f[1] = max(a, c), f[0] = max(max(b, d), f[1]);
    }
    void join(const int f[2]) {
        a += f[0], b += f[1], c += f[0], d += f[1], _ = 1;
    }
} node[MAX_N << 1], *now;

#define mid (l + r >> 1)
void pushdown(int l, int r) {
    int i = l + r | l != r;
    if (!now[i]._) return;
    now[l + mid | l != mid] *= now[i];
    now[mid + 1 + r | mid + 1 != r] *= now[i];
    now[i] = Matrix(0, -INF32, -INF32, 0);
}
void modify(int l, int r, int ml, int mr, const Matrix &mt) {
    if (ml <= l && r <= mr) return now[l + r | l != r] *= mt;
    pushdown(l, r);
    if (ml <= mid) modify(l, mid, ml, mr, mt);
    if (mid < mr) modify(mid + 1, r, ml, mr, mt);
}
void dump(int l, int r, int dl, int dr) {
    if (l == r) return now[l << 1].dump(f ++[0]);
    pushdown(l, r);
    if (dl <= mid) dump(l, mid, dl, dr);
    if (mid < dr) dump(mid + 1, r, dl, dr);
}
void join(int l, int r, int jl, int jr) {
    if (l == r) return now[l << 1].join(f ++[0]);
    pushdown(l, r);
    if (jl <= mid) join(l, mid, jl, jr);
    if (mid < jr) join(mid + 1, r, jl, jr);
}
void join_p(int l, int r, int jr, const int f[2]) {
    if (r <= jr) return now[l + r | l != r].join(f);
    pushdown(l, r);
    join_p(l, mid, jr, f);
    if (mid < jr) join_p(mid + 1, r, jr, f);
}
#undef mid

int main() {
    N = read_int(), Q = read_int();
    for (int i = 2, j; i <= N; i ++) {
        j = read_int();
        trb[i] = trs[j];
        trs[j] = i;
    }
    for (int i = N; i >= 1; i --) {
        for (int j = trs[i]; j; j = trb[j]) {
            if (hei[i] < hei[j] + 1) {
                hei[i] = hei[j] + 1;
                son[i] = j;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (!anc[i]) {
            anc[i] = i;
            seg[i] = seg_;
            seg_ += hei[i] << 1 | 1; 
        }
        if (son[i]) {
            anc[son[i]] = anc[i];
        }
    }
    for (int i = 1; i <= N; i ++) {
        val[i] = read_int();
    }
    for (int i = 1, x; i <= Q; i ++) {
        x = read_int(), qd[i] = read_int();
        qnext[i] = qlast[x], qlast[x] = i;
    }
    for (int u = N; u >= 1; u --) {
        int x = anc[u], hx = hei[x], hu = hei[u];
        now = node + seg[x];
        modify(0, hx, 0, hu, Matrix(0, val[u], 0, -INF32));
        for (int v = trs[u], hv; v; v = trb[v]) {
            if (v == son[u]) continue;
            hv = hei[v];
            now = node + seg[v], f = f_;
            dump(0, hv, 0, hv);
            now = node + seg[x], f = f_;
            join(0, hx, hu - hv - 1, hu - 1);
            if (hu - hv - 1) {
                join_p(0, hx, hu - hv - 2, f_[0]);
            }
        }
        for (int i = qlast[u]; i; i = qnext[i]) {
            now = node + seg[x], f = f_;
            dump(0, hx, hu - qd[i], hu - qd[i]);
            ans[i] = f_[0][0];
        }
    }
    for (int i = 1; i <= Q; i ++) {
        write_int(ans[i]), write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}