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
const int MAX_E = 400000 + 5;
const int MAX_SEG = 1 << 20 | 5;

int N, M;
int qr[MAX_N];
i64 qans[MAX_N];
int Nx, Ny, ax[MAX_E], ay[MAX_E];
struct Rectangle {
    int x0, y0, x1, y1;
    inline void read() {
        x0 = read_int();
        y0 = read_int();
        x1 = read_int();
        y1 = read_int();
    }
    inline void rotate() {
        int t0 = x0;
        int t1 = x1;
        x0 = y0;
        x1 = y1;
        y0 = -t1;
        y1 = -t0;
    }
};
Rectangle a[MAX_N];

struct Event {
    int x, y0, y1, d;
    inline bool operator < (const Event &b) const {
        return x < b.x;
    }
};


struct SegmentNode {
    int min, min_len, lazy;
};
SegmentNode node[MAX_SEG];

inline void segment_update(int i) {
    int t = min(node[i << 1].min, node[i << 1 | 1].min)
    node[i].min = t;
    node[i].min_len = (node[i << 1].min == t ? node[i << 1].min_len : 0)
                    + (node[i << 1 | 1].min == t ? node[i << 1 | 1].min_len : 0);
}

inline void segment_pushdown(int i) {
    int lz = node[i].lazy;
    node[i].lazy = 0;
    node[i << 1].min += lz;
    node[i << 1].lazy += lz;
    node[i << 1 | 1].min += lz;
    node[i << 1 | 1].lazy += lz;
}

void segment_build(int i, int l, int r) {
    if (r - l == 1)  {
        node[i].min = 0;
        node[i].min_len = ay[r] - ay[l];
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid, r);
        segment_update(i);
    }
    node[i].lazy = 0;
}







void solve() {
    Nx = 0;
    Ny = 0;
    for (int i = 1; i <= N; i ++) {
        ax[++ Nx] = a[i].x0;
        ax[++ Nx] = a[i].x1;
        ay[++ Ny] = a[i].y0;
        ay[++ Ny] = a[i].y1;
    }
    for (int i = 1; i <= M; i ++) {
        ay[++ Ny] = qr[i];
        ay[++ Ny] = -qr[i];
    }
    sort(ax + 1, ax + 1 + Nx);
    Nx = unique(ax + 1, ax + 1 + Nx) - ax - 1;
    sort(ay + 1, ay + 1 + Ny);
    Ny = unique(ay + 1, ay + 1 + Ny) - ay - 1;
    segment_build(1, 1, Ny);
    for (int i = 1; i <= N; i ++) {
        if (a[i].y0 > a[i].x1 || a[i].y1 < -a[i].x1) {
            continue;
        }
        int y0 = lower_bound(ay + 1, ay + 1 + Ny, a[i].y0) - ay;
        int y1 = lower_bound(ay + 1, ay + 1 + Ny, a[i].y1) - ay;
        if (a[i].x0 <= 0) {
            segment_add(1, 1, Ny, y0, y1, 1);
        } else {
            e[++ E] = (Event) {a[i].x0, y0, y1, 1};
        }
        if (a[i].x1 >= 0) {

        }
    }
    for (int i = 1; i <= M; i ++) {
        e[++ E] = (Event) {qr[i], 0, 0, 0};
    }











    for (int i = 1; i <= N; i ++) {
        a[i].rotate();
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].read();
    }
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        qr[i] = read_int();
    }
    for (int i = 0; i < 4; i ++) {
        solve();
    }
    for (int i = 1; i <= M; i ++) {
        printf("%lld\n", qans[i]);
    }
    return 0;
}
