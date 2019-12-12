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

int N;
struct Rectangle {
    int x1, y1, x2, y2;
    void read() {
        x1 = read_int();
        y1 = read_int();
        x2 = read_int();
        y2 = read_int();
    }
};
Rectangle a[MAX_N];

int Nx, Ny, ax[MAX_N], ay[MAX_N];

struct Event {
    int x, y1, y2, d;
    inline bool operator < (const Event &e) const {
        return x < e.x || (x == e.x && d > e.d);
    }
};
Event e[MAX_N];
int E;
i64 ans;

struct SegmentNode {
    int min, min_len, lazy;
};
SegmentNode node[MAX_SEG];

inline void segment_update(int i) {
    int ls = i << 1;
    int rs = i << 1 | 1;
    int m = min(node[ls].min, node[rs].min);
    node[i].min = m;
    node[i].min_len = (node[ls].min == m ? node[ls].min_len : 0)
                    + (node[rs].min == m ? node[rs].min_len : 0);
}

inline void segment_pushdown(int i) {
    int ls = i << 1;
    int rs = i << 1 | 1;
    int lz = node[i].lazy;
    node[i].lazy = 0;
    node[ls].min += lz;
    node[ls].lazy += lz;
    node[rs].min += lz;
    node[rs].lazy += lz;
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].min = 0;
        node[i].min_len = ay[l + 1] - ay[l];
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
    node[i].lazy = 0;
}

int segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i].min == 0 ? node[i].min_len : 0;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    int res = 0;
    if (ql <= mid) {
        res += segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res += segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
    return res;
}

void segment_add(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        node[i].min += mv;
        node[i].lazy += mv;
        return;
    }
    if (node[i].lazy) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_add(i << 1, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_add(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    segment_update(i);
}

void solve() {
    // printf("solve:\n");
    E = 0;
    for (int i = 1; i <= N; i ++) {
        e[++ E] = (Event) {a[i].x1, a[i].y1, a[i].y2, 1};
        e[++ E] = (Event) {a[i].x2, a[i].y1, a[i].y2, -1};
    }
    sort(e + 1, e + 1 + E);
    segment_build(1, 1, Ny - 1);
    for (int i = 1; i <= E; i ++) {
        if (e[i].d == 1) {
            int res = segment_query(1, 1, Ny - 1, e[i].y1, e[i].y2 - 1);
            // printf("(%d,%d,%d,%d):%d\n", ax[e[i].x], ay[e[i].y1], ay[e[i].y2], e[i].d, res);
            ans += res;
            segment_add(1, 1, Ny - 1, e[i].y1, e[i].y2 - 1, 1);
        } else {
            segment_add(1, 1, Ny - 1, e[i].y1, e[i].y2 - 1, -1);
            int res = segment_query(1, 1, Ny - 1, e[i].y1, e[i].y2 - 1);
            // printf("(%d,%d,%d,%d):%d\n", ax[e[i].x], ay[e[i].y1], ay[e[i].y2], e[i].d, res);
            ans += res;
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].read();
        ax[(i << 1) - 1] = a[i].x1;
        ax[i << 1] = a[i].x2;
        ay[(i << 1) - 1] = a[i].y1;
        ay[i << 1] = a[i].y2;
    }
    sort(ax + 1, ax + 1 + N + N);
    Nx = unique(ax + 1, ax + 1 + N + N) - ax - 1;
    sort(ay + 1, ay + 1 + N + N);
    Ny = unique(ay + 1, ay + 1 + N + N) - ay - 1;
    for (int i = 1; i <= N; i ++) {
        a[i].x1 = lower_bound(ax + 1, ax + 1 + Nx, a[i].x1) - ax;
        a[i].x2 = lower_bound(ax + 1, ax + 1 + Nx, a[i].x2) - ax;
        a[i].y1 = lower_bound(ay + 1, ay + 1 + Ny, a[i].y1) - ay;
        a[i].y2 = lower_bound(ay + 1, ay + 1 + Ny, a[i].y2) - ay;
    }
    solve();
    for (int i = 1; i <= N; i ++) {
        swap(a[i].x1, a[i].y1);
        swap(a[i].x2, a[i].y2);
    }
    for (int i = 1; i <= Nx || i <= Ny; i ++) {
        swap(ax[i], ay[i]);
    }
    swap(Nx, Ny);
    solve();
    printf("%lld\n", ans);
    return 0;
}