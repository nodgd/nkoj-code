#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 300000 + 5;
const int MAX_SEG = 1 << 20 | 5;
const i64 INF64 = 1e18;

int T, N, K;
int a[MAX_N], b[MAX_N], c[MAX_N];   //c[i] = cold    b[i] = hot

struct SegmentNode {
    i64 min, lazy;
} node[MAX_SEG];

#define mid (l + r >> 1)
void segment_update(int i) {
    node[i].min = min(node[i << 1].min, node[i << 1 | 1].min);
}
void segment_pushdown(int i) {
    i64 lz = node[i].lazy;
    node[i].lazy = 0;
    node[i << 1].min += lz;
    node[i << 1].lazy += lz;
    node[i << 1 | 1].min += lz;
    node[i << 1 | 1].lazy += lz;
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].min = INF64;
    } else {
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
i64 segment_query(int i, int l, int r, int pos) {
    if (l == r) {
        return node[i].min;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    i64 res = -1;
    if (pos <= mid) {
        res = segment_query(i << 1, l, mid, pos);
    } else {
        res = segment_query(i << 1 | 1, mid + 1, r, pos);
    }
    return res;
}
void segment_modify(int i, int l, int r, int pos, i64 val) {
    if (l == r) {
        node[i].min = min(node[i].min, val);
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    if (pos <= mid) {
        segment_modify(i << 1, l, mid, pos, val);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, pos, val);
    }
    segment_update(i);
}
void segment_add(int i, int l, int r, int ml, int mr, i64 mv) {
    if (ml <= l && r <= mr) {
        node[i].min += mv;
        node[i].lazy += mv;
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    if (ml <= mid) {
        segment_add(i << 1, l, mid, ml, mr, mv);
    }
    if (mid < mr) {
        segment_add(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    segment_update(i);
}
#undef mid

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d", &N, &K);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
        }
        for (int i = 1; i <= K; i ++) {
            scanf("%d", &c[i]);
        }
        for (int i = 1; i <= K; i ++) {
            scanf("%d", &b[i]);
        }
        segment_build(1, 0, K);
        segment_modify(1, 0, K, 0, 0);
        a[0] = 0;
        for (int i = 1; i <= N; i ++) {
            i64 t2 = node[1].min;
            i64 t3 = segment_query(1, 0, K, a[i]);
            i64 t1 = a[i] == a[i - 1] ? b[a[i]] : c[a[i]];
            i64 t4 = min(t2 + c[a[i]], t3 + b[a[i]]);
            // printf("i=%d, t1=%lld, t2=%lld, t3=%lld, t4=%lld\n", i, t1, t2, t3, t4);
            segment_add(1, 0, K, 0, K, t1);
            segment_modify(1, 0, K, a[i - 1], t4);
        }
        printf("%lld\n", node[1].min);
    }
    return 0;
}