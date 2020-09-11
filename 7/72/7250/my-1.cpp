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

typedef long long i64;

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;
const int INF32 = 999999999;

int N, Q, A;
int a[MAX_N], anext[MAX_N], alast[MAX_N], af[MAX_N], mex0[MAX_N];
i64 ans;
struct SegmentNode {
    int max, lazy;
    i64 sum;
};
SegmentNode node[MAX_SEG];

inline void segment_update(int i) {
    node[i].max = max(node[i << 1].max, node[i << 1 | 1].max);
    node[i].sum = node[i << 1].sum + node[i << 1 | 1].sum;
}

inline void segment_pushdown(int i, int l, int r) {
    int ls = i << 1;
    int rs = i << 1 | 1;
    int mid = l + r >> 1;
    int lz = node[i].lazy;
    node[i].lazy = INF32;
    node[ls].max = lz;
    node[ls].sum = 1ll * lz * (mid - l + 1);
    node[ls].lazy = lz;
    node[rs].max = lz;
    node[rs].sum = 1ll * lz * (r - mid);
    node[rs].lazy = lz;
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].max = mex0[l];
        node[i].sum = mex0[l];
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
    node[i].lazy = INF32;
}

int segment_query_pos(int i, int l, int r, int qv) {
    if (l == r) {
        return node[i].max >= qv ? l : l + 1;
    }
    if (node[i].lazy < INF32) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1;
    if (qv <= node[i << 1].max) {
        return segment_query_pos(i << 1, l, mid, qv);
    } else {
        return segment_query_pos(i << 1 | 1, mid + 1, r, qv);
    }
}

void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        node[i].max = mv;
        node[i].sum = 1ll * mv * (r - l + 1);
        node[i].lazy = mv;
        return;
    }
    if (node[i].lazy < INF32) {
        segment_pushdown(i, l, r);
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

int mian() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = min(read_int(), N + 1);
        A = A < a[i] ? a[i] : A;
    }
    for (int i = 0; i <= A; i ++) {
        alast[i] = N + 1;
    }
    for (int i = N; i >= 1; i --) {
        anext[i] = alast[a[i]];
        alast[a[i]] = i;
    }
    for (int i = 1, j = 0; i <= N; i ++) {
        for (af[a[i]] = 1; af[j]; j ++);
        mex0[i] = j;
    }
    segment_build(1, 1, N);
    for (int i = 1; i <= N; i ++) {
        ans += node[1].sum;
        if (a[i] <= N) {
            int pos = segment_query_pos(1, 1, N, a[i] + 1);
            if (pos < anext[i]) {
                segment_modify(1, 1, N, pos, anext[i] - 1, a[i]);
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}

int main() {
    int T = read_int();
    while (T --) {
        mian();
        memset(node, 0, sizeof(node));
        memset(alast, 0, sizeof(alast));
        memset(anext, 0, sizeof(anext));
        memset(mex0, 0, sizeof(mex0));
        memset(af, 0, sizeof(af));
        ans = 0;
    }
    return 0;
}