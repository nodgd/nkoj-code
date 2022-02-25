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

typedef __int128_t i128;
const int MAX_N = 1000000 + 5;
const i64 INF64 = 1ll << 60;

inline i64 add(i64 a, i64 b) {
    return a + b > INF64 ? INF64 : a + b;
}
inline i64 mul(i64 a, i64 b) {
    i128 t = (i128)a * b;
    return t > INF64 ? INF64 : t;
}

i64 K;
int N, elast[MAX_N];
struct Edge {
    int x, y, next;
} e[MAX_N << 1];

int fath[MAX_N], siz[MAX_N], dep[MAX_N];
int son[MAX_N], anc[MAX_N], gson[MAX_N];
int dfn[MAX_N], id[MAX_N], dfn_;

i64 h[MAX_N][2], f[MAX_N][2], g[MAX_N][2];
int srg[MAX_N][2], srk[MAX_N], sid[MAX_N], srk_;
vector<int> ver;

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1;
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_, gson[u] = id[dfn[u] = ++ dfn_] = u;
    if (son[u]) dfs_tcp_2(son[u], anc_), gson[u] = gson[son[u]];
    g[u][0] = g[u][1] = 1;
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
            g[u][0] = mul(g[u][0], add(f[v][0], f[v][1]));
            g[u][1] = mul(g[u][1], f[v][0]);
        }
    }
    int s = son[u];
    f[u][0] = mul(mul(h[u][0], g[u][0]), add(f[s][0], f[s][1]));
    f[u][1] = mul(mul(h[u][1], g[u][1]), f[s][0]);
}

#define mid (l + r >> 1)
namespace SONSEG {
    struct SegmentNode {
        int ls, rs;
        i64 p0, p1;
    } node[MAX_N << 1];
    int segroot[MAX_N], total;

    inline void segment_update(int i) {
        int ls = node[i].ls, rs = node[i].rs;
        node[i].p0 = mul(node[ls].p0, node[rs].p0);
        node[i].p1 = mul(node[ls].p1, node[rs].p1);
    }
    void segment_build(int &i, int l, int r) {
        i = ++ total;
        if (l == r) {
            int u = sid[l];
            node[i].p0 = add(f[u][0], f[u][1]);
            node[i].p1 = f[u][0];
        } else {
            segment_build(node[i].ls, l, mid);
            segment_build(node[i].rs, mid + 1, r);
            segment_update(i);
        }
    }
    void segment_modify(int i, int l, int r, int pos) {
        if (l == r) {
            int u = sid[l];
            node[i].p0 = add(f[u][0], f[u][1]);
            node[i].p1 = f[u][0];
            return;
        }
        if (pos <= mid) {
            segment_modify(node[i].ls, l, mid, pos);
        } else {
            segment_modify(node[i].rs, mid + 1, r, pos);
        }
        segment_update(i);
    }
    
    void init() {
        for (int u = 1; u <= N; u ++) {
            srg[u][0] = srk_ + 1;
            for (int j = elast[u], v; j; j = e[j].next) {
                if ((v = e[j].y) != fath[u] && v != son[u]) {
                    sid[srk[v] = ++ srk_] = v;
                }
            }
            srg[u][1] = srk_;
            if (srg[u][0] > srg[u][1]) continue;
            segment_build(segroot[u], srg[u][0], srg[u][1]);
        }
    }
    void modify(int u) {
        if (int v = fath[u]) {
            segment_modify(segroot[v], srg[v][0], srg[v][1], srk[u]);
            g[v][0] = node[segroot[v]].p0;
            g[v][1] = node[segroot[v]].p1;
        }
    }
}

namespace MATSEG {
    struct Matrix {
        static Matrix I;
        i64 a, b, c, d;
        Matrix() {}
        Matrix(i64 a_, i64 b_, i64 c_, i64 d_) : a(a_), b(b_), c(c_), d(d_) {}
        inline void reset(int u) {
            a = b = mul(h[u][0], g[u][0]);
            c = mul(h[u][1], g[u][1]);
            d = 0;
        }
    };
    Matrix qres, Matrix::I(1, 0, 0, 1);
    Matrix operator * (const Matrix a, const Matrix b) {
        return Matrix(
            add(mul(a.a, b.a), mul(a.b, b.c)),
            add(mul(a.a, b.b), mul(a.b, b.d)),
            add(mul(a.c, b.a), mul(a.d, b.c)),
            add(mul(a.c, b.b), mul(a.d, b.d))
        );
    }

    struct SegmentNode {
        int ls, rs;
        Matrix mat;
    } node[MAX_N << 1];
    int segroot[MAX_N], total;

    inline void segment_update(int i) {
        node[i].mat = node[node[i].ls].mat * node[node[i].rs].mat;
    }
    void segment_build(int &i, int l, int r) {
        i = ++ total;
        if (l == r) return node[i].mat.reset(id[l]);
        segment_build(node[i].ls, l, mid);
        segment_build(node[i].rs, mid + 1, r);
        segment_update(i);
    }
    void segment_modify(int i, int l, int r, int pos) {
        if (l == r) return node[i].mat.reset(id[l]);
        pos <= mid ?
        segment_modify(node[i].ls, l, mid, pos) :
        segment_modify(node[i].rs, mid + 1, r, pos);
        segment_update(i);
    }
    void segment_query(int i, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return qres = qres * node[i].mat, (void)0;
        if (ql <= mid) segment_query(node[i].ls, l, mid, ql, qr);
        if (mid < qr) segment_query(node[i].rs, mid + 1, r, ql, qr);
    }
    void init() {
        for (int i = 1; i <= N; i ++) {
            if (i != anc[i]) continue;
            segment_build(segroot[i], dfn[i], dfn[gson[i]]);
        }
    }
    i64 query(int u) {
        qres = Matrix::I;
        segment_query(segroot[anc[u]], dfn[anc[u]], dfn[gson[u]], dfn[u], dfn[gson[u]]);
        f[u][0] = qres.a, f[u][1] = qres.c;
        return add(qres.a, qres.c);
    }
    void modify(int u, int ty) {
        h[u][0] = ty != 1, h[u][1] = ty != 0;
        for (; u; u = fath[u]) {
            segment_modify(segroot[anc[u]], dfn[anc[u]], dfn[gson[u]], dfn[u]);
            if (!fath[u = anc[u]]) break;
            query(u), SONSEG::modify(u);
        }
    }
}
#undef mid

int main() {
    N = read_int(), K = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int() + 1;
        e[j].x = x, j ++;
        e[j].y = x, j ++;
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int y = read_int() + 1;
        e[j].y = y, e[j].next = elast[e[j].x], elast[e[j].x] = j, j ++;
        e[j].x = y, e[j].next = elast[e[j].x], elast[e[j].x] = j, j ++;
    }
    f[0][0] = 1, f[0][1] = 0;
    for (int i = 1; i <= N; i ++) {
        h[i][0] = 1, h[i][1] = 0;
        g[i][0] = 1, g[i][1] = 1;
    }
    for (int i = 1, s = read_int(); i <= s; i ++) {
        int x = read_int() + 1;
        ver.push_back(x);
        h[x][0] = 0, h[x][1] = 1;
    }
    sort(ver.begin(), ver.end());
    int u = ver.size() ? ver.back() : 0, uu = u;
    for (int v = u + 1; v <= N; v ++) {
        h[v][0] = 1, h[v][1] = 1;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    SONSEG::init();
    MATSEG::init();
    while (1) {
        for (int v = uu; v > u; v --) {
            MATSEG::modify(v, 2);
        }
        i64 k = MATSEG::query(1) - 1;
        if (K <= k) break;  // ver + [u+1 ~ N 至少选1个]
        if (ver.empty()) return 0;  // 无解
        K -= k, uu = u;
        u = ver.back(), ver.pop_back();
        MATSEG::modify(u, 0);
    }
    for (u ++; u <= N; u ++) {
        MATSEG::modify(u, 1);
        i64 k = MATSEG::query(1);
        if (K == 1 && K <= k) break;
        if (K <= k) K --;
        else K -= k, MATSEG::modify(u, 0);
    }
    for (int v = u + 1; v <= N; v ++) {
        MATSEG::modify(v, 0);
    }
    for (int i = 1, t = 0; i <= N; i ++) {
        if (h[i][1]) printf("%s%d", t ++ ? " " : "", i - 1);
    }
    printf("\n");
    return 0;
}