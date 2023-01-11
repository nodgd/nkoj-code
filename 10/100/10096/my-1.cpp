#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M, ans;
int A, a[MAX_N], av[MAX_N], alast[MAX_N], anext[MAX_N];
int root[MAX_N], total, total__;
struct SegmentNode {
    int ls, rs, val;
} node[60000000];

#define mid (l + r >> 1)
void segment_add_2(int &i, int l, int r, int y) {
    if (i <= total__) node[++ total] = node[i], i = total;
    node[i].val ++;
    if (l < r) y <= mid ? 
    segment_add_2(node[i].ls, l, mid, y) :
    segment_add_2(node[i].rs, mid + 1, r, y);
}
void segment_add_1(int &i, int l, int r, int x, int y) {
    if (i <= total__) node[++ total] = node[i], i = total;
    segment_add_2(node[i].val, 0, N + 1, y);
    if (l < r) x <= mid ? 
    segment_add_1(node[i].ls, l, mid, x, y) :
    segment_add_1(node[i].rs, mid + 1, r, x, y);
}
int segment_query_2(int i, int l, int r, int yl) {
    if (!i || yl <= l) return node[i].val;
    return segment_query_2(node[i].rs, mid + 1, r, yl) + 
    (yl <= mid ? segment_query_2(node[i].ls, l, mid, yl) : 0);
}
int segment_query_1(int i, int l, int r, int xr, int yl) {
    if (!i) return 0;
    if (r <= xr) return segment_query_2(node[i].val, 0, N + 1, yl);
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
        segment_add_1(root[i], 0, N + 1, alast[i], N + 1);
        for (int j = alast[i]; j; j = anext[j]) {
            segment_add_1(root[i], 0, N + 1, anext[j], j);
        }
    }
    fprintf(stderr, "clock=%d, total=%d\n", clock(), total);
    for (int i = 1; i <= M; i ++, ans = max(ans, 0)) {
        int ql, qr, qk, l, r, k;
        scanf("%d%d%d", &ql, &qr, &qk);
        ql = (ql ^ ans) % N + 1;
        qr = (qr ^ ans) % N + 1;
        if (ql > qr) swap(ql, qr);
        qk = (qk ^ ans) % (qr - ql + 1) + 1;
        for (l = 1, r = A + 1; l < r; k < qk ? l = mid + 1 : r = mid) {
            k = mid - segment_query_1(root[mid], 0, N + 1, ql - 1, qr + 1);
        }
        printf("%d\n", ans = l <= A ? av[l] : -1);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}