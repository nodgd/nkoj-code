#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb, reof = 0;
inline char read_char() {
    return rp == rt ? ((rt = rb + fread(rb, 1, BUFFER_SIZE, stdin)) == rb ? -1 : (rp = rb, *rp ++)) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != -1 && ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == -1) {
        return reof = -1;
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
const int MAX_SEG = 1 << 20 | 5;
const int INF32 = 1e9;

int N, M;
struct SegmentNode {
    int min, cmin, smin, lazy;
    i64 sum;
    void modify(int mv) {
        if (min >= mv) return;
        sum += 1ll * (mv - min) * cmin;
        min = mv, lazy = mv;
    }
} node[MAX_SEG];

void segment_update(int i) {
    SegmentNode &a = node[i];
    SegmentNode &b = node[i << 1];
    SegmentNode &c = node[i << 1 | 1];
    if (b.min < c.min) {
        a.min = b.min, a.cmin = b.cmin, a.smin = min(b.smin, c.min);
    } else if (b.min > c.min) {
        a.min = c.min, a.cmin = c.cmin, a.smin = min(b.min, c.smin);
    } else {
        a.min = b.min, a.cmin = b.cmin + c.cmin, a.smin = min(b.smin, c.smin);
    }
    a.sum = b.sum + c.sum;
}
void segment_build(int i, int l, int r) {
    node[i].lazy = 0;
    if (l == r) {
        node[i].min = r;
        node[i].cmin = 1;
        node[i].smin = INF32;
        node[i].sum = r;
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
void segment_pushdown(int i) {
    int lz = node[i].lazy;
    node[i].lazy = 0;
    node[i << 1].modify(lz);
    node[i << 1 | 1].modify(lz);
}
void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (node[i].min >= mv) return;
    if (ml <= l && r <= mr && node[i].smin > mv) {
        return node[i].modify(mv);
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

int main() {
    while (N = read_int(), M = read_int(), !reof) {
        segment_build(1, 1, N);
        i64 sum = N * (N + 1ll) >> 1;
        for (int i = 1; i <= M; i ++) {
            int l = read_int(), r = read_int();
            segment_modify(1, 1, N, l, r, r);
            printf("%lld\n", node[1].sum - sum);
            sum = node[1].sum;
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}