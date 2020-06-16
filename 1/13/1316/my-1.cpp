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

const int MAX_SEG = 1 << 20 | 5;
const int INF32 = 999999999;

int N, M;
struct SegmentNode {
    int sum, ansl, ansr, ans;
} node[MAX_SEG], res;
SegmentNode operator + (SegmentNode &a, SegmentNode &b) {
    SegmentNode c;
    c.sum = a.sum + b.sum;
    c.ansl = max(a.ansl, a.sum + b.ansl);
    c.ansr = max(a.ansr + b.sum, b.ansr);
    c.ans = max(max(a.ans, b.ans), a.ansr + b.ansl);
    return c;
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        int x = read_int();
        node[i].sum = x;
        node[i].ansl = x;
        node[i].ansr = x;
        node[i].ans = x;
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        node[i] = node[i << 1] + node[i << 1 | 1];
    }
}
void segment_modify(int i, int l, int r, int pos, int val) {
    if (l == r) {
        node[i].sum = val;
        node[i].ansl = val;
        node[i].ansr = val;
        node[i].ans = val;
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_modify(i << 1, l, mid, pos, val);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, pos, val);
    }
    node[i] = node[i << 1] + node[i << 1 | 1];
}
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        res = res + node[i];
        return;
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
    segment_build(1, 1, N);
    while (M --) {
        int k = read_int();
        int x = read_int();
        int y = read_int();
        if (k == 1) {
            swap(x, x > y ? y : x);
            res = (SegmentNode) {0, -INF32, -INF32, -INF32};
            segment_query(1, 1, N, x, y);
            printf("%d\n", res.ans);
        } else {
            segment_modify(1, 1, N, x, y);
        }
    }
    return 0;
}