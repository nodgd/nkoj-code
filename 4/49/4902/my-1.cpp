// 线段树套线段树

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

const int MAX_N = 50000 + 5;
const int MAX_SEG_1 = 1 << 18 | 5;
const int MAX_SEG_2 = 20000000 + 5;
const int INF32 = 0x7fffffff;

int N, Q;
int A, a[MAX_N], ar[MAX_N << 1];
int q[MAX_N][4];

int root[MAX_SEG_1], total;
struct SegmentNode {
    int ls, rs, cnt;
} node[MAX_SEG_2];

#define mid (l + r >> 1)
int segment_2_query_cnt(int i, int l, int r, int ql, int qr) {
    if (!node[i].cnt || ql <= l && r <= qr) return node[i].cnt;
    int res = 0;
    if (ql <= mid) res += segment_2_query_cnt(node[i].ls, l, mid, ql, qr);
    if (mid < qr) res += segment_2_query_cnt(node[i].rs, mid + 1, r, ql, qr);
    return res;
}
int segment_1_query_cnt(int i, int l, int r, int v, int ql, int qr) {
    if (r <= v) return segment_2_query_cnt(root[i], 1, N, ql, qr);
    int res = segment_1_query_cnt(i << 1, l, mid, v, ql, qr);
    if (mid < v) res += segment_1_query_cnt(i << 1 | 1, mid + 1, r, v, ql, qr);
    return res;
}
int segment_1_query_kth(int i, int l, int r, int k, int ql, int qr) {
    if (l == r) return l;
    int lcnt = segment_2_query_cnt(root[i << 1], 1, N, ql, qr);
    return k <= lcnt ?
    segment_1_query_kth(i << 1, l, mid, k, ql, qr) :
    segment_1_query_kth(i << 1 | 1, mid + 1, r, k - lcnt, ql, qr);
}
int segment_1_query_prev(int i, int l, int r, int v, int ql, int qr) {
    if (r <= v) {
        int cnt = segment_2_query_cnt(root[i], 1, N, ql, qr);
        return !cnt ? 0 : segment_1_query_kth(i, l, r, cnt, ql, qr);
    } else {
        int res = v <= mid ? 0 : segment_1_query_prev(i << 1 | 1, mid + 1, r, v, ql, qr);
        return res ? res : segment_1_query_prev(i << 1, l, mid, v, ql, qr);
    }
}
int segment_1_query_next(int i, int l, int r, int v, int ql, int qr) {
    if (v <= l) {
        int cnt = segment_2_query_cnt(root[i], 1, N, ql, qr);
        return !cnt ? 0 : segment_1_query_kth(i, l, r, 1, ql, qr);
    } else {
        int res = mid < v ? 0 : segment_1_query_next(i << 1, l, mid, v, ql, qr);
        return res ? res : segment_1_query_next(i << 1 | 1, mid + 1, r, v, ql, qr);
    }
}

void segment_2_modify(int &i, int l, int r, int p, int d) {
    node[i = i ? i : ++ total].cnt += d;
    if (l < r) p <= mid ? 
    segment_2_modify(node[i].ls, l, mid, p, d) :
    segment_2_modify(node[i].rs, mid + 1, r, p, d);
}
void segment_1_modify(int i, int l, int r, int v, int p, int d) {
    segment_2_modify(root[i], 1, N, p, d);
    if (l < r) v <= mid ? 
    segment_1_modify(i << 1, l, mid, v, p, d) :
    segment_1_modify(i << 1 | 1 , mid + 1, r, v, p, d);
}
#undef mid

void op_1(int l, int r, int v) {
    v = lower_bound(ar + 1, ar + 1 + A, v) - ar - 1;
    int res = segment_1_query_cnt(1, 1, A, v, l, r);
    printf("%d\n", res + 1);
}
void op_2(int l, int r, int k) {
    int res = segment_1_query_kth(1, 1, A, k, l, r);
    printf("%d\n", ar[res]);
}
void op_3(int p, int v) {
    segment_1_modify(1, 1, A, a[p], p, -1);
    a[p] = lower_bound(ar + 1, ar + 1 + A, v) - ar;
    segment_1_modify(1, 1, A, a[p], p, 1);
}
void op_4(int l, int r, int v) {
    v = lower_bound(ar + 1, ar + 1 + A, v) - ar - 1;
    int res = v < 1 ? 0 : segment_1_query_prev(1, 1, A, v, l, r);
    printf("%d\n", res ? ar[res] : -INF32);
}
void op_5(int l, int r, int v) {
    v = upper_bound(ar + 1, ar + 1 + A, v) - ar;
    int res = v > A ? 0 : segment_1_query_next(1, 1, A, v, l, r);
    printf("%d\n", res ? ar[res] : INF32);
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = ar[i] = read_int();
    }
    a[N + 1] = INF32;
    a[N + 2] = -INF32;
    A = N + 2;
    for (int i = 1; i <= Q; i ++) {
        int op = q[i][0] = read_int();
        q[i][1] = read_int();
        q[i][2] = read_int();
        if (op == 3) {
            ar[++ A] = q[i][2];
        } else {
            q[i][3] = read_int();
        }
    }

    sort(ar + 1, ar + 1 + A);
    A = unique(ar + 1, ar + 1 + A) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
        segment_1_modify(1, 1, A, a[i], i, 1);
    }
    for (int i = 1; i <= Q; i ++) {
        int op = q[i][0];
        if (op == 1) {
            op_1(q[i][1], q[i][2], q[i][3]);
        } else if (op == 2) {
            op_2(q[i][1], q[i][2], q[i][3]);
        } else if (op == 3) {
            op_3(q[i][1], q[i][2]);
        } else if (op == 4) {
            op_4(q[i][1], q[i][2], q[i][3]);
        } else {
            op_5(q[i][1], q[i][2], q[i][3]);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}