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

const int MAX_N = 200000 + 4;
const int MAX_SEG = 1 << 19 | 5;

int N, M;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];
int id[MAX_N][2], id_, a0[MAX_N];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    dep[u] = dep[fa] + 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    id[u][0] = ++ id_;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    id[u][1] = id_;
}

enum {
    COV = 1,
    ADD = 2,
    SUM = 3,
    MAX = 4,
};
struct SegmentNode {
    i64 sum;
    int max, lzc, lza;
    inline void modify(int val, int len, int op) {
        if (op == COV) {
            sum = 1ll * val * len;
            max = val;
            lzc = val;
            lza = 0;
        } else if (op == ADD) {
            sum += 1ll * val * len;
            max += val;
            lza += val;
        }
    }
} node[MAX_SEG];
inline void segment_update(int i) {
    node[i].sum = node[i << 1].sum + node[i << 1 | 1].sum;
    node[i].max = max(node[i << 1].max, node[i << 1 | 1].max);
}
inline void segment_pushdown(int i, int l, int r) {
    int mid = l + r >> 1, val;
    if (val = node[i].lzc) {
        node[i << 1].modify(val, mid - l + 1, COV);
        node[i << 1 | 1].modify(val, r - mid, COV);
        node[i].lzc = 0;
    }
    if (val = node[i].lza) {
        node[i << 1].modify(val, mid - l + 1, ADD);
        node[i << 1 | 1].modify(val, r - mid, ADD);
        node[i].lza = 0;
    }
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].modify(a0[l], 1, COV);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
void segment_modify(int i, int l, int r, int ml, int mr, int mv, int op) {
    if (ml <= l && r <= mr) {
        node[i].modify(mv, r - l + 1, op);
        return;
    }
    if (node[i].lzc || node[i].lza) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mv, op);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv, op);
    }
    segment_update(i);
}
i64 segment_query(int i, int l, int r, int ql, int qr, int op) {
    if (ql <= l && r <= qr) {
        return op == SUM ? node[i].sum : op == MAX ? node[i].max : 0;
    }
    if (node[i].lzc || node[i].lza) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1;
    i64 res_1 = 0, res_2 = 0;
    if (ql <= mid) {
        res_1 = segment_query(i << 1, l, mid, ql, qr, op);
    }
    if (mid + 1 <= qr) {
        res_2 = segment_query(i << 1 | 1, mid + 1, r, ql, qr, op);
    }
    return op == SUM ? res_1 + res_2 : op == MAX ? max(res_1, res_2) : 0;
}

void op_1() {
    int x = read_int(), t = read_int();
    segment_modify(1, 1, N, id[x][0], id[x][0], t, ADD);
}
void op_2() {
    int x = read_int(), t = read_int();
    segment_modify(1, 1, N, id[x][0], id[x][0], t, COV);
}
void op_3() {
    int x = read_int();
    i64 res = segment_query(1, 1, N, id[x][0], id[x][0], SUM);
    printf("%lld\n", res);
}
void op_4() {
    int x = read_int(), y = read_int(), t = read_int();
    while (anc[x] != anc[y]) {
        if (dep[anc[x]] < dep[anc[y]]) {
            swap(x, y);
        }
        segment_modify(1, 1, N, id[anc[x]][0], id[x][0], t, ADD);
        x = fath[anc[x]];
    }
    if (dep[x] < dep[y]) {
        swap(x, y);
    }
    segment_modify(1, 1, N, id[y][0], id[x][0], t, ADD);
}
void op_5() {
    int x = read_int(), y = read_int(), t = read_int();
    while (anc[x] != anc[y]) {
        if (dep[anc[x]] < dep[anc[y]]) {
            swap(x, y);
        }
        segment_modify(1, 1, N, id[anc[x]][0], id[x][0], t, COV);
        x = fath[anc[x]];
    }
    if (dep[x] < dep[y]) {
        swap(x, y);
    }
    segment_modify(1, 1, N, id[y][0], id[x][0], t, COV);
}
void op_6() {
    int x = read_int(), y = read_int();
    i64 res = 0;
    while (anc[x] != anc[y]) {
        if (dep[anc[x]] < dep[anc[y]]) {
            swap(x, y);
        }
        res += segment_query(1, 1, N, id[anc[x]][0], id[x][0], SUM);
        x = fath[anc[x]];
    }
    if (dep[x] < dep[y]) {
        swap(x, y);
    }
    res += segment_query(1, 1, N, id[y][0], id[x][0], SUM);
    printf("%lld\n", res);
}
void op_7() {
    int x = read_int(), y = read_int();
    i64 res = 0;
    while (anc[x] != anc[y]) {
        if (dep[anc[x]] < dep[anc[y]]) {
            swap(x, y);
        }
        res = max(res, segment_query(1, 1, N, id[anc[x]][0], id[x][0], MAX));
        x = fath[anc[x]];
    }
    if (dep[x] < dep[y]) {
        swap(x, y);
    }
    res = max(res, segment_query(1, 1, N, id[y][0], id[x][0], MAX));
    printf("%lld\n", res);
}
void op_8() {
    int x = read_int(), t = read_int();
    segment_modify(1, 1, N, id[x][0], id[x][1], t, ADD);
}
void op_9() {
    int x = read_int(), t = read_int();
    segment_modify(1, 1, N, id[x][0], id[x][1], t, COV);
}
void op_10() {
    int x = read_int();
    i64 res = segment_query(1, 1, N, id[x][0], id[x][1], SUM);
    printf("%lld\n", res);
}
void op_11() {
    int x = read_int();
    i64 res = segment_query(1, 1, N, id[x][0], id[x][1], MAX);
    printf("%lld\n", res);
}

void (*const op_func[])() = {
    NULL, op_1, op_2, op_3, op_4, op_5,
    op_6, op_7, op_8, op_9, op_10, op_11,
};
int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 1; i <= N; i ++) {
        a0[id[i][0]] = read_int();
    }
    segment_build(1, 1, N);
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        op_func[op]();
    }
    return 0;
}