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
const int MAX_H = 18 << 1 | 5;
const int MAX_N = 1 << 18 | 5;
const int MAX_SEG = 1 << 20 | 5;

int H, Q;
int lev[MAX_N], root[MAX_H], total_node;
struct SegmentNode {
    int ls, rs;
    i64 sum : 60, rev: 4;
} node[MAX_SEG];

inline void segment_pushdown(int i) {
    SegmentNode &p = node[i];
    swap(p.ls, p.rs);
    p.rev ^= 1;
    node[p.ls].rev ^= 1;
    node[p.rs].rev ^= 1;
}
inline void segment_update(int i) {
    node[i].sum = node[node[i].ls].sum + node[node[i].rs].sum;
}
void segment_build(int &i, int l, int r) {
    i = ++ total_node;
    if (l == r) {
        node[i].sum = read_int();
    } else {
        int mid = l + r >> 1;
        segment_build(node[i].ls, l, mid);
        segment_build(node[i].rs, mid + 1, r);
        segment_update(i);
    }
}
int segment_query(int i, int l, int r, int qp) {
    if (l == r) {
        return node[i].sum;
    }
    if (node[i].rev) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (qp <= mid) {
        return segment_query(node[i].ls, l, mid, qp);
    } else {
        return segment_query(node[i].rs, mid + 1, r, qp);
    }
}
void segment_modify(int i, int l, int r, int mp, int mv) {
    if (l == r) {
        node[i].sum = mv;
        return;
    }
    if (node[i].rev) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (mp <= mid) {
        segment_modify(node[i].ls, l, mid, mp, mv);
    } else {
        segment_modify(node[i].rs, mid + 1, r, mp, mv);
    }
    segment_update(i);
}
int* segment_subtree(int &i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return &i;
    }
    if (node[i].rev) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1, *res = NULL;
    if (ql <= mid) {
        res = segment_subtree(node[i].ls, l, mid, ql, qr);
    } else {
        res = segment_subtree(node[i].rs, mid + 1, r, ql, qr);
    }
    segment_update(i);
    return res;
}

int get_value(int x) {
    int h = lev[x];
    return segment_query(root[h], 1 << h - 1, (1 << h) - 1, x);
}
void set_value(int x, int v) {
    int h = lev[x];
    segment_modify(root[h], 1 << h - 1, (1 << h) - 1, x, v);
}
void get_path(int &n, int p[], int x, int y) {
    static int m, q[MAX_H];
    for (n = m = 0; x != y;) {
        if (lev[x] >= lev[y]) {
            p[++ n] = x, x >>= 1;
        } else {
            q[++ m] = y, y >>= 1;
        }
    }
    for (p[++ n] = x; m > 0; p[++ n] = q[m --]);
}
int* get_subtree(int x, int d) {
    int h = lev[x] + d;
    return segment_subtree(root[h], 1 << h - 1, (1 << h) - 1, x << d, (x + 1 << d) - 1);
}
void operate_0() {
    static int n, p[MAX_H];
    int x = read_int(), y = read_int();
    get_path(n, p, x, y);
    for (int i = 1, j = n; i < j; i ++, j --) {
        x = get_value(p[i]);
        y = get_value(p[j]);
        set_value(p[i], y);
        set_value(p[j], x);
    }
}
void operate_1() {
    int x = read_int(), d = read_int();
    for (; d --; ) {
        int *p = get_subtree(x, d);
        node[*p].rev ^= 1;
    }
}
void operate_2() {
    int x = read_int(), y = read_int(), d = read_int();
    for (; d --; ) {
        int *px = get_subtree(x, d);
        int *py = get_subtree(y, d);
        swap(*px, *py);
        get_subtree(x, d);
        get_subtree(y, d);
    }
}
void operate_3() {
    static int n, p[MAX_H];
    int x = read_int(), y = read_int();
    get_path(n, p, x, y);
    i64 res = 0;
    for (int i = 1; i <= n; i ++) {
        res += get_value(p[i]);
    }
    printf("%lld\n", res);
}
void operate_4() {
    int x = read_int(), d = read_int();
    i64 res = 0;
    for (; d --; ) {
        int *p = get_subtree(x, d);
        res += node[*p].sum;
    }
    printf("%lld\n", res);
}
void (*operate_func[5])() = {
    operate_0, operate_1, operate_2, operate_3, operate_4
};
int main() {
    H = read_int(), Q = read_int();
    for (int h = 1; h <= H; h ++) {
        int l = 1 << h - 1, r = (1 << h) - 1;
        for (int i = l; i <= r; i ++) lev[i] = h;
        segment_build(root[h], l, r);
    }
    for (; Q --; ) {
        int op = read_int();
        operate_func[op]();
    }
    return 0;
}