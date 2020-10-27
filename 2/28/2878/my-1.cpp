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

const int MAX_N = 400000 + 5;
const int MAX_SEG = 1 << 20 | 5;
const i64 INF64 = 1e18;

int N, n, Ty;
i64 lastans;
struct Vec2d {
    int x, y;
    inline bool operator < (const Vec2d &b) const {
        return x < b.x || x == b.x && y < b.y;
    }
} a[MAX_N];
int ai[MAX_N], ai_[MAX_N];
int c_[MAX_N * 22], *chead = c_;
int *cu[MAX_SEG], nu[MAX_SEG];
int *cd[MAX_SEG], nd[MAX_SEG];

inline i64 dot(int i, int j) {
    return 1ll * a[i].x * a[j].x + 1ll * a[i].y * a[j].y;
}
inline i64 cross(int i, int j) {
    return 1ll * a[i].x * a[j].y - 1ll * a[j].x * a[i].y;
}
inline i64 cross(int i, int j, int k) {
    return 1ll * (a[j].x - a[i].x) * (a[k].y - a[i].y) - 1ll * (a[k].x - a[i].x) * (a[j].y - a[i].y);
}

void merge_vec2d(int l, int mid, int r) {
    for (int i = l, j = mid + 1, k = l; k <= r; ) {
        if (i <= mid && (j > r || a[ai[i]] < a[ai[j]])) {
            ai_[k ++] = ai[i ++];
        } else {
            ai_[k ++] = ai[j ++];
        }
    }
    for (int i = l; i <= r; i ++) {
        ai[i] = ai_[i];
    }
}
void convex_build(int l, int r, int &n, int dir) {
    for (int i = l; i <= r; i ++) {
        int ii = ai[i];
        for (; n > 1 && cross(chead[n - 1], chead[n], ii) * dir >= 0; n --);
        chead[++ n] = ii;
    }
}
void convex_query(int *c, int n) {
    int l = 1, r = n;
    while (l < r) {
        int mid = l + r >> 1;
        i64 tmp = dot(0, c[mid + 1]) - dot(0, c[mid]);
        if (tmp > 0) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    i64 res = dot(0, c[l]);
    lastans = max(lastans, res);
}

void segment_insert(int i, int l, int r, int pos) {
    int mid = l + r >> 1;
    if (l < r) {
        if (pos <= mid) {
            segment_insert(i << 1, l, mid, pos);
        } else {
            segment_insert(i << 1 | 1, mid + 1, r, pos);
        }
    }
    if (pos == r) {
        merge_vec2d(l, mid, r);
        convex_build(l, r, nu[i], 1);
        cu[i] = chead, chead += nu[i];
        convex_build(l, r, nd[i], -1);
        cd[i] = chead, chead += nd[i];
    }
}
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        if (a[0].y > 0 || a[0].y == 0 && a[0].x <= 0) {
            convex_query(cu[i], nu[i]);
        } else {
            convex_query(cd[i], nd[i]);
        }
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
    do Ty = read_char();
    while (Ty < 'A');
    for (int i = 1; i <= N; i ++) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        int x, y, l, r;
        x = read_int();
        y = read_int();
        if (op == 'Q') {
            l = read_int();
            r = read_int();
        }
        if (Ty != 'E') {
            x ^= lastans & 0x7fffffff;
            y ^= lastans & 0x7fffffff;
            l ^= lastans & 0x7fffffff;
            r ^= lastans & 0x7fffffff;
        }
        if (op == 'A') {
            a[++ n] = (Vec2d) {x, y};
            ai[n] = n;
            segment_insert(1, 1, N, n);
        } else {
            a[0] = (Vec2d) {x, y};
            lastans = -INF64;
            segment_query(1, 1, N, l, r);
            printf("%lld\n", lastans);
        }
    }
    return 0;
}