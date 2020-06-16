#include <stdio.h>

typedef long long i64;

#define BUFFER_SIZE (1 << 20)
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
int read_int() {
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
i64 read_i64() {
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
void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
void write_i64(i64 x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

i64 get_min(i64 a, i64 b) {
    return a < b ? a : b;
}
i64 get_max(i64 a, i64 b) {
    return a > b ? a : b;
}
i64 get_max3(i64 a, i64 b, i64 c) {
    a = a < b ? b : a;
    a = a < c ? c : a;
    return a;
}
i64 get_max4(i64 a, i64 b, i64 c, i64 d) {
    a = a < b ? b : a;
    a = a < c ? c : a;
    a = a < d ? d : a;
    return a;
}

#define MAX_N (100000 + 5)
#define MAX_SEG (1 << 19 | 5)
#define INF64 ((i64)(1e18 + 1e9))

int N, Q;
i64 W, lastans;

int E = 2, elast[MAX_N];
struct Edge {
    int y, next;
    i64 z;
} e[MAX_N << 1];
void add_edge(int x, int y, i64 z) {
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

typedef struct SegmentNode_ {
    i64 min, max, lm, mr, lmr, lazy;
} SegmentNode;
SegmentNode node[MAX_SEG];
void node_init(SegmentNode *no, i64 d) {
    no->min = no->max = d;
    no->lm = no->mr = -d;
    no->lmr = 0;
}
void node_modify(SegmentNode *no, i64 lz) {
    no->min += lz;
    no->max += lz;
    no->lm -= lz;
    no->mr -= lz;
    no->lazy += lz;
}
void segment_update(int i) {
    register SegmentNode *c = node + i;
    register const SegmentNode *a = node + (i << 1);
    register const SegmentNode *b = node + (i << 1 | 1);
    c->min = get_min(a->min, b->min);
    c->max = get_max(a->max, b->max);
    c->lm = get_max3(a->lm, b->lm, a->max - (b->min << 1));
    c->mr = get_max3(a->mr, b->mr, -(a->min << 1) + b->max);
    c->lmr = get_max4(a->lmr, b->lmr, a->lm + b->max, a->max + b->mr);
}
void segment_pushdown(int i) {
    i64 lz = node[i].lazy;
    node[i].lazy = 0;
    node_modify(&node[i << 1], lz);
    node_modify(&node[i << 1 | 1], lz);
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node_init(&node[i], dis[tid[l]]);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
void segment_modify(int i, int l, int r, int ml, int mr, i64 mv) {
    if (ml <= l && r <= mr) {
        node_modify(&node[i], mv);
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
    if (fath[x] == y) {
        int t = x;
        x = y;
        y = t;
    }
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