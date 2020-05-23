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

const int MAX_N = 100000 + 5;
const int MAX_F = 10000 + 5;
const int MAX_SEG = 5000000 + 5;

int N, K, X, F;
long long ans;
struct Station {
    int x, r, f;
    bool operator < (const Station &b) const {
        return r > b.r;
    }
} a[MAX_N];

int root[MAX_F], total_node;
struct SegmentNode {
    int cnt, son[2];
} node[MAX_SEG];

void segment_insert(int &i, int l, int r, int x) {
    i = i ? i : ++ total_node;
    node[i].cnt ++;
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (x <= mid) {
        segment_insert(node[i].son[0], l, mid, x);
    } else {
        segment_insert(node[i].son[1], mid + 1, r, x);
    }
}
int segment_query(int i, int l, int r, int xl, int xr) {
    if (!i || xl <= l && r <= xr) {
        return node[i].cnt;
    }
    int mid = l + r >> 1, res = 0;
    if (xl <= mid) {
        res += segment_query(node[i].son[0], l, mid, xl, xr);
    }
    if (mid + 1 <= xr) {
        res += segment_query(node[i].son[1], mid + 1, r, xl, xr);
    }
    return res;
}

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int();
        a[i].r = read_int();
        a[i].f = read_int();
        X = max(X, a[i].x);
        F = max(F, a[i].f);
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        int fl = max(1, a[i].f - K);
        int fr = min(F, a[i].f + K);
        int xl = a[i].x - a[i].r;
        int xr = a[i].x + a[i].r;
        for (int f = fl; f <= fr; f ++) {
            ans += segment_query(root[f], 1, X, xl, xr);
        }
        segment_insert(root[a[i].f], 1, X, a[i].x);
    }
    printf("%lld\n", ans);
    return 0;
}