// DFS序+线段树维护动态直径，这是我写的第5个本质不同的算法，我就不信了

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
const int MAX_N = 500000 + 5;
const int MAX_SEG = 1 << 21 | 5;
const i64 INF64 = 1e18;

int T, Q, N;
int op_x[MAX_N], op_c[MAX_N], col[MAX_N];
int E, elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
i64 dis[MAX_N];
int dfn[MAX_N][2], V, ver[MAX_N << 1];

void add_edge(int x, int y, int z) {
    E ++, e[E].y = y, e[E].z = z, e[E].next = elast[x], elast[x] = E;
    E ++, e[E].y = x, e[E].z = z, e[E].next = elast[y], elast[y] = E;
}
void dfs_init(int u, int fa) {
    ver[++ V] = u, dfn[u][0] = V;
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa) {
            dis[v] = dis[u] + e[j].z;
            dfs_init(v, u);
            ver[++ V] = u;
        }
    }
    dfn[u][1] = V;
}

struct Item {
    i64 d1, d2;
    int c1;
};
const Item None = (Item){-INF64, -INF64, -1};
Item operator + (const Item &a, i64 b) {
    Item c = a;
    c.d1 += b, c.d2 += b;
    return c;
}
i64 operator + (const Item &a, const Item &b) {
    if (a.c1 != b.c1) {
        return a.d1 + b.d1;
    } else {
        return max(a.d1 + b.d2, a.d2 + b.d1);
    }
}
void join(Item &c, const Item &a, const Item &b) {
    if (a.d1 > b.d1) {
        c.d2 = max(a.d2, a.c1 == b.c1 ? b.d2 : b.d1);
        c.d1 = a.d1, c.c1 = a.c1;
    } else {
        c.d2 = max(b.d2, b.c1 == a.c1 ? a.d2 : a.d1);
        c.d1 = b.d1, c.c1 = b.c1;
    }
}

struct SegmentNode {
    Item mx, lm, mr;
    i64 mn, lmr;
    void reset(i64 d) {
        mx = None, lm = None, mr = None;
        mn = d, lmr = 0;
    }
    void set(i64 d, int c) {
        mx.d1 = d, mx.c1 = c;
        lm.d1 = -d, lm.c1 = c;
        mr.d1 = -d, mr.c1 = c;
    }
} node[MAX_SEG];

#define mid (l + r >> 1)
void segment_update(int i) {
    SegmentNode &c = node[i], &a = node[i << 1], &b = node[i << 1 | 1];
    join(c.mx, a.mx, b.mx);
    join(c.lm, a.lm, b.lm);
    join(c.lm, c.lm, a.mx + b.mn * -2);
    join(c.mr, a.mr, b.mr);
    join(c.mr, c.mr, b.mx + a.mn * -2);
    c.mn = min(a.mn, b.mn);
    c.lmr = max(a.lmr, b.lmr);
    c.lmr = max(c.lmr, a.mx + b.mr);
    c.lmr = max(c.lmr, a.lm + b.mx);
}
void segment_build(int i, int l, int r) {
    node[i].reset(dis[ver[l]]);
    if (l == r) return;
    segment_build(i << 1, l, mid);
    segment_build(i << 1 | 1, mid + 1, r);
    node[i].mn = min(node[i << 1].mn, node[i << 1 | 1].mn);
}
void segment_modify(int i, int l, int r, int mp) {
    if (l == r) return node[i].set(dis[ver[l]], col[ver[l]]);
    mp <= mid ? 
    segment_modify(i << 1, l, mid, mp) :
    segment_modify(i << 1 | 1, mid + 1, r, mp);
    segment_update(i);
}
#undef mid

void __main() {
    Q = read_int();
    op_x[0] = N = 1;
    op_c[0] = read_int();
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        if (op == 0) {
            int fa = read_int();
            op_x[i] = ++ N;
            op_c[i] = read_int();
            int z = read_int();
            add_edge(fa, N, z);
        } else {
            op_x[i] = read_int();
            op_c[i] = read_int();
        }
    }
    dfs_init(1, 0);
    segment_build(1, 1, V);
    for (int i = 0, x; i <= Q; i ++) {
        col[x = op_x[i]] = op_c[i];
        segment_modify(1, 1, V, dfn[x][0]);
        if (dfn[x][0] != dfn[x][1]) {
            segment_modify(1, 1, V, dfn[x][1]);
        }
        if (i) printf("%lld\n", node[1].lmr);
    }

    for (int i = 1; i <= N; i ++) elast[i] = 0;
    V = E = 0;
}

int main() {
    for (T = read_int(); T --; ) __main();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}