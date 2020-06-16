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
inline void write_i64(i64 x) {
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

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 19 | 5;
const i64 INF64 = 1e18 + 1e9;

int N, Q;
i64 W, lastans;

int E = 2, elast[MAX_N];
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

int fath[MAX_N], dfn[MAX_N][2], T, tid[MAX_N << 1];
i64 dis[MAX_N];
void dfs_init(int u, int fa) {
    fath[u] = fa;
    dfn[u][0] = ++ T;
    dfn[u][1] = T;
    tid[T] = u;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dis[v] = dis[u] + e[j].z;
            dfs_init(v, u);
            dfn[u][1] = ++ T;
            tid[T] = u;
        }
    }
}

struct SegmentNode {
    i64 min, max, lm, mr, lmr, lazy;
    inline void init(i64 d) {
        min = max = d;
        lm = mr = -d;
        lmr = -INF64;
    }
    inline void modify(i64 lz) {
        min += lz;
        max += lz;
        lm -= lz;
        mr -= lz;
        lazy += lz;
    }
} node[MAX_SEG];
inline void segment_update(int i) {
    register SegmentNode *c = node + i;
    register const SegmentNode *a = node + (i << 1);
    register const SegmentNode *b = node + (i << 1 | 1);
    c->min = min(a->min, b->min);
    c->max = max(a->max, b->max);
    c->lm = max(max(a->lm, b->lm), a->max - (b->min << 1));
    c->mr = max(max(a->mr, b->mr), -(a->min << 1) + b->max);
    c->lmr = max(max(a->lmr, b->lmr), max(a->lm + b->max, a->max + b->mr));
}
inline void segment_pushdown(int i) {
    i64 lz = node[i].lazy;
    node[i].lazy = 0;
    node[i << 1].modify(lz);
    node[i << 1 | 1].modify(lz);
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].init(dis[tid[l]]);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
void segment_modify(int i, int l, int r, int ml, int mr, i64 mv) {
    if (ml <= l && r <= mr) {
        node[i].modify(mv);
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    segment_update(i);
}

i64 modify_query(int k, i64 w) {
    int x = e[k << 1].y, y = e[k << 1 | 1].y;
    swap(x, fath[x] == y ? y : x);
    segment_modify(1, 1, T, dfn[y][0], dfn[y][1], w - e[k << 1].z);
    e[k << 1].z = e[k << 1 | 1].z = w;
    return node[1].lmr;
}
int main() {
    N = read_int();
    Q = read_int();
    W = read_i64();
    for (int i = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        i64 z = read_i64();
        add_edge(x, y, z);
        add_edge(y, x, z);
    }
    dfs_init(1, 0);
    segment_build(1, 1, T);
    while (Q --) {
        int k = read_int();
        i64 w = read_i64();
        k = (k + lastans) % (N - 1) + 1;
        w = (w + lastans) % W;
        lastans = modify_query(k, w);
        write_i64(lastans);
        write_char('\n');
    }
    write_flush();
    return 0;
}