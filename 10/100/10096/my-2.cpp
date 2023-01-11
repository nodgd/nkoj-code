#include <bits/stdc++.h>

using namespace std;

typedef unsigned int u32;
#define pc __builtin_popcount
const int MAX_N = 100000 + 5;

int N, M, ans;
int A, a[MAX_N], av[MAX_N], alast[MAX_N], anext[MAX_N];
u32 root[MAX_N], total, total__;
struct SegmentNode {
    u32 ls, rs, val;
    inline void add(int y) {
        if (y < 32) ls |= 1u << y;
        else if (y < 64) rs |= 1u << y - 32;
        else val |= 1u << y - 64;
    }
    inline int query(int y) const {
        if (y < 0) return pc(ls) + pc(rs) + pc(val);
        else if (y < 32) return pc(ls >> y) + pc(rs) + pc(val);
        else if (y < 64) return pc(rs >> y - 32) + pc(val);
        else return pc(val >> y - 64);
    }
} node[40000000];

#define mid (l + r >> 1)
void segment_add_2(u32 &i, int l, int r, int y) {
    if (i <= total__) node[++ total] = node[i], i = total;
    if (r - l < 96) {
        node[i].add(y - l);
    } else {
        node[i].val ++;
        if (l < r) y <= mid ? 
        segment_add_2(node[i].ls, l, mid, y) :
        segment_add_2(node[i].rs, mid + 1, r, y);
    }
}
void segment_add_1(u32 &i, int l, int r, int x, int y) {
    if (i <= total__) node[++ total] = node[i], i = total;
    segment_add_2(node[i].val, 1, N + A, y);
    if (l < r) x <= mid ? 
    segment_add_1(node[i].ls, l, mid, x, y) :
    segment_add_1(node[i].rs, mid + 1, r, x, y);
}
int segment_query_2(u32 i, int l, int r, int yl) {
    if (r - l < 96) {
        return node[i].query(yl - l);
    } else {
        if (!i || yl <= l) return node[i].val;
        return segment_query_2(node[i].rs, mid + 1, r, yl) + 
        (yl <= mid ? segment_query_2(node[i].ls, l, mid, yl) : 0);
    }
}
int segment_query_1(u32 i, int l, int r, int xr, int yl) {
    if (!i) return 0;
    if (r <= xr) return segment_query_2(node[i].val, 1, N + A, yl);
    return segment_query_1(node[i].ls, l, mid, xr, yl) + 
    (mid < xr ? segment_query_1(node[i].rs, mid + 1, r, xr, yl) : 0);
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]), av[i] = a[i];
    }
    sort(av + 1, av + 1 + N);
    A = unique(av + 1, av + 1 + N) - av - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(av + 1, av + 1 + A, a[i]) - av;
        anext[i] = alast[a[i]], alast[a[i]] = i;
    }
    for (int i = 1; i <= A; i ++) {
        root[i] = root[i - 1], total__ = total;
        segment_add_1(root[i], 0, N, alast[i], N + i);
        for (int j = alast[i]; j; j = anext[j]) {
            segment_add_1(root[i], 0, N, anext[j], j);
        }
    }
    fprintf(stderr, "init: clock=%d, total=%d\n", clock(), total);
    for (int i = 1; i <= M; i ++, ans = max(ans, 0)) {
        int ql, qr, qk, l, r, k;
        scanf("%d%d%d", &ql, &qr, &qk);
        ql = (ql ^ ans) % N + 1;
        qr = (qr ^ ans) % N + 1;
        if (ql > qr) swap(ql, qr);
        qk = (qk ^ ans) % (qr - ql + 1) + 1;
        for (l = 1, r = A + 1; l < r; k < qk ? l = mid + 1 : r = mid) {
            k = mid - segment_query_1(root[mid], 0, N, ql - 1, qr + 1);
        }
        printf("%d\n", ans = l <= A ? av[l] : -1);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}