#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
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

const int MAX_N = 1000000 + 5;
const i64 INF64 = 1ll << 60;
typedef __int128_t i128;
inline i64 add(i64 a, i64 b) { return a + b > INF64 ? INF64 : a + b; }
inline i64 mul(i64 a, i64 b) { i128 t = (i128)a * b; return t > INF64 ? INF64 : t; }

i64 K;
struct Edge { int x, y, next; } e[MAX_N << 1];
int N, elast[MAX_N], fath[MAX_N], siz[MAX_N], son[MAX_N], anc[MAX_N], gson[MAX_N];
int dfn[MAX_N], id[MAX_N], dfn_, srg[MAX_N][2], srk[MAX_N], sid[MAX_N], srk_;
vector<int> ver;

struct Pair {
    i64 a, b;
    Pair() {}
    Pair(i64 a_, i64 b_) : a(a_), b(b_) {}
    inline Pair operator * (const Pair &t) const { return Pair(mul(a, t.a), mul(b, t.b)); }
    inline void operator *= (const Pair &t) { *this = *this * t; }
    inline Pair dp() const { return Pair(add(a, b), a); }
    inline void dp(const Pair &t) { *this = t.dp(); }
} h[MAX_N], g[MAX_N], f[MAX_N];

struct Matrix {
    static Matrix I;
    i64 a, b, c, d;
    Matrix() {}
    Matrix(i64 a_, i64 b_, i64 c_, i64 d_) : a(a_), b(b_), c(c_), d(d_) {}
    inline void re(int u) {
        a = b = mul(h[u].a, g[u].a), c = mul(h[u].b, g[u].b), d = 0;
    }
    inline Matrix operator * (const Matrix &t) const {
        return Matrix(
            add(mul(a, t.a), mul(b, t.c)), add(mul(a, t.b), mul(b, t.d)), 
            add(mul(c, t.a), mul(d, t.c)), add(mul(c, t.b), mul(d, t.d))
        );
    }
    inline void operator *= (const Matrix &t) { *this = *this * t; }
} Matrix::I(1, 0, 0, 1);

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, siz[u] = 1;
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) == fa) continue;
        dfs_tcp_1(v, u), siz[u] += siz[v];
        son[u] = siz[son[u]] < siz[v] ? v : son[u];
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_, gson[u] = id[dfn[u] = ++ dfn_] = u;
    if (son[u]) dfs_tcp_2(son[u], anc_), gson[u] = gson[son[u]];
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) == fath[u] || v == son[u]) continue;
        dfs_tcp_2(v, v), g[u] *= f[v].dp();
    }
    f[u] = h[u] * g[u] * f[son[u]].dp();
}

#define mid (l + r >> 1)
namespace SON {
    struct SegmentNode { int ls, rs; Pair p; } node[MAX_N << 1];
    int segroot[MAX_N], total;

    inline void segment_update(int i) {
        node[i].p = node[node[i].ls].p * node[node[i].rs].p;
    }
    void segment_build(int &i, int l, int r) {
        i = ++ total;
        if (l == r) return node[i].p.dp(f[sid[l]]);
        segment_build(node[i].ls, l, mid);
        segment_build(node[i].rs, mid + 1, r);
        segment_update(i);
    }
    void segment_modify(int i, int l, int r, int pos) {
        if (l == r) return node[i].p.dp(f[sid[l]]);
        pos <= mid ?
        segment_modify(node[i].ls, l, mid, pos) :
        segment_modify(node[i].rs, mid + 1, r, pos);
        segment_update(i);
    }

    void init() {
        for (int u = 1; u <= N; u ++) {
            srg[u][0] = srk_ + 1;
            for (int j = elast[u], v; j; j = e[j].next) {
                if ((v = e[j].y) == fath[u] || v == son[u]) continue;
                sid[srk[v] = ++ srk_] = v;
            }
            srg[u][1] = srk_;
            if (srg[u][0] > srg[u][1]) continue;
            segment_build(segroot[u], srg[u][0], srg[u][1]);
        }
    }
    void modify(int u) {
        if (int v = fath[u]) {
            segment_modify(segroot[v], srg[v][0], srg[v][1], srk[u]),
            g[v] = node[segroot[v]].p;
        }
    }
}

namespace DDP {
    struct SegmentNode { int ls, rs; Matrix mat; } node[MAX_N << 1];
    int segroot[MAX_N], total;
    Matrix qres;

    inline void segment_update(int i) {
        node[i].mat = node[node[i].ls].mat * node[node[i].rs].mat;
    }
    void segment_build(int &i, int l, int r) {
        i = ++ total;
        if (l == r) return node[i].mat.re(id[l]);
        segment_build(node[i].ls, l, mid);
        segment_build(node[i].rs, mid + 1, r);
        segment_update(i);
    }
    void segment_modify(int i, int l, int r, int pos) {
        if (l == r) return node[i].mat.re(id[l]);
        pos <= mid ?
        segment_modify(node[i].ls, l, mid, pos) :
        segment_modify(node[i].rs, mid + 1, r, pos);
        segment_update(i);
    }
    void segment_query(int i, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return qres *= node[i].mat;
        if (ql <= mid) segment_query(node[i].ls, l, mid, ql, qr);
        if (mid < qr) segment_query(node[i].rs, mid + 1, r, ql, qr);
    }
    void init() {
        dfs_tcp_1(1, 0), dfs_tcp_2(1, 1), SON::init();
        for (int i = 1; i <= N; i ++) {
            if (i != anc[i]) continue;
            segment_build(segroot[i], dfn[i], dfn[gson[i]]);
        }
    }
    i64 query(int u) {
        qres = Matrix::I;
        segment_query(segroot[anc[u]], dfn[anc[u]], dfn[gson[u]], dfn[u], dfn[gson[u]]);
        return add(f[u].a = qres.a, f[u].b = qres.c);
    }
    void modify(int u, int ty) {
        for (h[u] = Pair(ty != 1, ty != 0); u; u = fath[u]) {
            segment_modify(segroot[anc[u]], dfn[anc[u]], dfn[gson[u]], dfn[u]);
            if (!fath[u = anc[u]]) break;
            query(u), SON::modify(u);
        }
    }
}
#undef mid

int main() {
    N = read_int(), K = read_int();
    for (int i = 1; i < N; i ++) e[i * 2 - 1].x = e[i * 2].y = read_int() + 1;
    for (int i = 1; i < N; i ++) e[i * 2 - 1].y = e[i * 2].x = read_int() + 1;
    for (int i = 1; i <= N - 1 << 1; i ++) e[i].next = elast[e[i].x], elast[e[i].x] = i;
    f[0] = Pair(1, 0);
    for (int i = 1; i <= N; i ++) h[i] = Pair(1, 0), g[i] = Pair(1, 1);
    for (int i = 1, s = read_int(); i <= s; i ++) ver.push_back(read_int() + 1);
    for (int x: ver) h[x] = Pair(0, 1);
    sort(ver.begin(), ver.end());
    int u = ver.size() ? ver.back() : 0, uu = u;
    for (int v = u + 1; v <= N; v ++) h[v] = Pair(1, 1);
    for (DDP::init(); ;) {
        for (int v = uu; v > u; v --) DDP::modify(v, 2);
        i64 k = DDP::query(1) - 1;
        if (K <= k) break;
        if (ver.empty()) return 0;
        K -= k, uu = u, u = ver.back(), ver.pop_back();
        DDP::modify(u, 0);
    }
    for (u ++; u <= N; u ++) {
        DDP::modify(u, 1);
        i64 k = DDP::query(1);
        if (K == 1 && K <= k) break;
        if (K <= k) K --;
        else K -= k, DDP::modify(u, 0);
    }
    for (int v = u + 1; v <= N; v ++) DDP::modify(v, 0);
    for (int i = 1; i <= N; i ++) if (h[i].b) printf("%d ", i - 1);
    return 0;
}