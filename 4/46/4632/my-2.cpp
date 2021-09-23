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
typedef double f64;
inline f64 read_f64() {
    f64 x = 0;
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
    if (ch == '.') {
        f64 y = 0.1;
        for (ch = read_char(); ch >= '0' && ch <= '9'; ch = read_char(), y *= 0.1) {
            x += y * (ch - '0');
        }
    }
    return flag ? -x : x;
}

const int MAX_N = 500000 + 5;
const int MAX_SEG = 1 << 20 | 5;

int N;
f64 K;
int a[MAX_N], b[MAX_N];
int fath[MAX_N], siz[MAX_N], dep[MAX_N];

struct SegmentNode {
    int min, cnt, hid;
} node[MAX_SEG];

void segment_update(int i) {
    auto &a = node[i], &b = node[i << 1], &c = node[i << 1 | 1];
    a.min = b.hid ? c.hid ? MAX_N : c.min : b.min;
    a.cnt = (b.hid ? 0 : b.cnt) + (c.hid ? 0 : c.cnt);
    // printf("            segment_update: i=%d, a=(min=%d,hid=%d), b=(min=%d,hid=%d), c=(min=%d,hid=%d)\n", 
    //     i, a.min, a.hid, b.min, b.hid, c.min, c.hid
    // );
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].min = l;
        node[i].cnt = 1;
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
int segment_query_kth(int i, int l, int r, int k) {
    if (l == r) {
        return l;
    }
    int mid = l + r >> 1;
    if (!node[i << 1 | 1].hid && k <= node[i << 1 | 1].cnt) {
        return segment_query_kth(i << 1 | 1, mid + 1, r, k);
    } else {
        return segment_query_kth(i << 1, l, mid, k - (node[i << 1 | 1].hid ? 0 : node[i << 1 | 1].cnt));
    }
}
int segment_query_pos(int i, int l, int r, int x) {
    // printf("        segment_query_pos: l=%d,r=%d,x=%d,  rs.hid=%d,rs.min=%d\n", l, r, x, node[i << 1 | 1].hid, node[i << 1 | 1].min);
    if (l == r) {
        return l;
    }
    int mid = l + r >> 1;
    if (node[i << 1 | 1].hid || x < node[i << 1 | 1].min) {
        return segment_query_pos(i << 1, l, mid, x);
    } else {
        return segment_query_pos(i << 1 | 1, mid + 1, r, x);
    }
}
int segment_query_cnt(int i, int l, int r, int ql, int qr) {
    if (node[i].hid) {
        return 0;
    } else if (ql <= l && r <= qr) {
        return node[i].cnt;
    }
    int mid = l + r >> 1, res = 0;
    if (ql <= mid) {
        res += segment_query_cnt(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res += segment_query_cnt(i << 1 | 1, mid + 1, r, ql, qr);
    }
    return res;
}
void segment_modify_erase(int i, int l, int r, int p) {
    // if (l == 1 && r == N) printf("    segment_modify_erase: p=%d\n", p);
    if (l == r) {
        node[i].min = MAX_N;
        node[i].cnt = 0;
        return;
    }
    int mid = l + r >> 1;
    if (p <= mid) {
        segment_modify_erase(i << 1, l, mid, p);
    } else {
        segment_modify_erase(i << 1 | 1, mid + 1, r, p);
    }
    segment_update(i);
    // printf("        segment_modify_erase: l=%d,r=%d, min=%d\n", l, r, node[i].min);
}
void segment_modify_hide(int i, int l, int r, int hl, int hr, int ht) {
    if (hl <= l && r <= hr) {
        node[i].hid += ht;
        return;
    }
    int mid = l + r >> 1;
    if (hl <= mid) {
        segment_modify_hide(i << 1, l, mid, hl, hr, ht);
    }
    if (mid + 1 <= hr) {
        segment_modify_hide(i << 1 | 1, mid + 1, r, hl, hr, ht);
    }
    segment_update(i);
}

int main() {
    N = read_int(), K = read_f64();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    sort(a + 1, a + 1 + N);
    segment_build(1, 1, N);
    for (int i = N; i >= 1; i --) {
        fath[i] = i / K;
        siz[fath[i]] += ++ siz[i];
    }
    for (int i = 1; i <= N; i ++) {
        dep[i] = dep[fath[i]] + 1;
    }
    for (int il = 1, ir; il <= N; il = ir) {
        for (ir = il; ir <= N && dep[il] == dep[ir]; ir ++);
        // printf("il=%d, ir=%d\n", il, ir);
        static int x[MAX_N], l[MAX_N], c[MAX_N], r[MAX_N];
        for (int i = il; i < ir; i ++) {
            x[i] = segment_query_kth(1, 1, N, siz[i]);
            l[i] = segment_query_pos(1, 1, N, x[i]);
            b[i] = a[l[i]];
            c[i] = segment_query_cnt(1, 1, N, l[i], N);
            r[i] = segment_query_kth(1, 1, N, c[i] - siz[i] + 1);
            // printf("    i=%d, x=%d,l=%d,c=%d,r=%d\n", i, x[i], l[i], c[i], r[i]);
            segment_modify_hide(1, 1, N, l[i], l[i], 1);
            segment_modify_hide(1, 1, N, l[i] + 1, r[i], 1);
        }
        // printf("    back\n");
        for (int i = ir - 1; i >= il; i --) {
            segment_modify_hide(1, 1, N, l[i] + 1, r[i], -1);
            // segment_modify_erase(1, 1, N, l[i]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", b[i], i < N ? ' ' : '\n');
    }
    return 0;
}