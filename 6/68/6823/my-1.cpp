#include <stdio.h>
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

const int MAX_N = 150000 + 5;

int N, M, P, K;
struct SegmentNode {
    int x[6][2];
    int n, lzc, lza;
    void cover(int v, int len) {
        n = 1;
        x[0][0] = v;
        x[0][1] = len;
        lzc = v;
        lza = 0;
    }
    void add(int v) {
        for (int j = 0; j < n; j ++) {
            x[0][0] += v;
        }
        lza += v;
    }
    void print(int len) {
        int c = (P * len + 99) / 100;
        printf("qans.print:\n");
        printf("n=%d, len=%d, c=%d\n", n, len, c);
        for (int j = 0; j < n; j ++) {
            printf("(%d,%d)", x[j][0], x[j][1]);
        }
        printf("\n");
        for (; n > 0 && x[n - 1][1] < c; n --);
        for (int j = 1, k; j < n; j ++) {
            int t = x[j][0];
            for (int k = j - 1; k >= 0 && x[k][0] > t; k --) {
                x[k + 1][0] = x[k][0];
            }
            x[k + 1][0] = t;
        }
        printf("%d ", n);
        for (int j = 0; j < n; j ++) {
            printf("%d%c", x[j][0], j + 1 < n ? ' ' : '\n');
        }
    }
} node[1 << 19];

void segment_pushdown(int i, int l, int r) {
    int v, mid = l + r >> 1;
    if (v = node[i].lzc) {
        node[i].lzc = 0;
        node[i << 1].cover(v, mid - l + 1);
        node[i << 1 | 1].cover(v, r - mid);
    }
    if (v = node[i].lza) {
        node[i].lza = 0;
        node[i << 1].add(v);
        node[i << 1 | 1].add(v);
    }
}

void segment_update(SegmentNode &a, const SegmentNode &b, const SegmentNode &c) {
    static int n, x[20][2], pos[MAX_N * 3];
    for (int j = 0; j < b.n; j ++) {
        x[j][0] = b.x[j][0];
        x[j][1] = b.x[j][1];
        pos[x[j][0]] = j + 1;
    }
    n = b.n;
    for (int j = 0, k; j < c.n; j ++) {
        if (k = pos[c.x[j][0]]) {
            x[k - 1][1] += c.x[j][1];
        } else {
            x[n][0] = c.x[j][0];
            x[n][1] = c.x[j][1];
            n ++;
        }
    }
    for (int j = 0; j < n; j ++) {
        pos[x[j][0]] = 0;
    }
    for (int j = 1, k; j < n; j ++) {
        int t0 = x[j][0], t1 = x[j][1];
        for (k = j - 1; k >= 0 && x[k][1] < t1; k --) {
            x[k + 1][0] = x[k][0];
            x[k + 1][1] = x[k][1];
        }
        x[k + 1][0] = t0;
        x[k + 1][1] = t1;
    }
    int t1 = n > K ? x[n][1] : 0;
    a.n = n > K ? K : n;
    for (int j = 0; j < a.n; j ++) {
        a.x[j][0] = x[j][0];
        a.x[j][1] = x[j][1] - t1;
    }
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].n = 1;
        node[i].x[0][0] = read_int();
        node[i].x[0][1] = 1;
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(node[i], node[i << 1], node[i << 1 | 1]);
    }
    // printf("build: i=%d,l=%d,r=%d\n", i, l, r);
    // printf("    {n=%d,", node[i].n);
    // for (int j = 0; j < node[i].n; j ++) {
    //     printf("(%d,%d)", node[i].x[j][0], node[i].x[j][1]);
    // }
    // printf("\n");
}

void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        if (mv) {
            node[i].cover(mv, r - l + 1);
        } else {
            node[i].add(mv);
        }
        return;
    }
    if (node[i].lzc || node[i].lza) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    segment_update(node[i], node[i << 1], node[i << 1 | 1]);
}

SegmentNode qans;
void segment_query(int i, int l, int r, int ql, int qr) {
    // printf("query: i=%d,l=%d,r=%d\n", i, l, r);
    // printf("    {n=%d,", node[i].n);
    // for (int j = 0; j < node[i].n; j ++) {
    //     printf("(%d,%d)", node[i].x[j][0], node[i].x[j][1]);
    // }
    // printf("\n");
    if (ql <= l && r <= qr) {
        segment_update(qans, qans, node[i]);
        return;
    }
    if (node[i].lzc || node[i].lza) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
}

int main() {
    N = read_int();
    M = read_int();
    P = read_int();
    K = 100 / P;
    segment_build(1, 1, N);
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int l = read_int();
        int r = read_int();
        int x = op == 1 ? read_int() : 0;
        // printf("main: i=%d        op=%d,l=%d,r=%d,x=%d\n", i, op, l, r, x);
        if (op <= 2) {
            segment_modify(1, 1, N, l, r, x);
        } else {
            qans.n = 0;
            segment_query(1, 1, N, l, r);
            qans.print(r - l + 1);
        }
    }
    return 0;
}