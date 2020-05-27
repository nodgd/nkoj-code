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
const int MAX_E = 500000 + 5;
const int MAX_SEG = 1 << 19 | 5;

int N, Q, X, E;
int a[MAX_N][4], q[MAX_N];
i64 ans[MAX_N];
struct Event {
    int ty, x;
    bool operator < (const Event &e) const {
        return x < e.x || x == e.x && ty < e.ty;
    }
} e[MAX_E];
int Y, y[MAX_N << 1];
struct SegmentNode {
    int len, cov;
} node[MAX_SEG];

void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= y[l] && y[r] <= mr) {
        node[i].cov += mv;
    } else {
        int mid = l + r >> 1;
        if (ml < y[mid]) {
            segment_modify(i << 1, l, mid, ml, mr, mv);
        }
        if (y[mid] < mr) {
            segment_modify(i << 1 | 1, mid, r, ml, mr, mv);
        }
    }
    node[i].len = node[i].cov ? y[r] - y[l] : r - l == 1 ? 0 : node[i << 1].len + node[i << 1 | 1].len;
}
int segment_query(int i, int l, int r, int ql, int qr) {
    if (!i || ql <= y[l] && y[r] <= qr) {
        return node[i].len;
    } else if (qr <= y[l] || y[r] <= ql) {
        return 0;
    } else if (node[i].cov) {
        return min(y[r], qr) - max(y[l], ql);
    } else if (r - l == 1) {
        return 0;
    }
    int mid = l + r >> 1, res = 0;
    if (ql < y[mid]) {
        res += segment_query(i << 1, l, mid, ql, qr);
    }
    if (y[mid] < qr) {
        res += segment_query(i << 1 | 1, mid, r, ql, qr);
    }
    return res;
}

void solve() {
    E = 0, Y = 0;
    for (int i = 1; i <= N; i ++) {
        if (a[i][2] > a[i][1] && a[i][3] > -a[i][2]) {
            y[++ Y] = a[i][1];
            y[++ Y] = a[i][3];
            e[++ E] = (Event) {i + Q, a[i][0]};
            e[++ E] = (Event) {- i - Q, a[i][2]};
            int y0 = abs(a[i][1]);
            if (a[i][0] < y0 && y0 < a[i][2]) {
                e[++ E] = (Event) {0, y0};
            }
            int y1 = abs(a[i][3]);
            if (a[i][0] < y1 && y1 < a[i][2]) {
                e[++ E] = (Event) {0, y1};
            }
        }
    }
    e[++ E] = (Event) {0, 0};
    for (int i = 1; i <= Q; i ++) {
        e[++ E] = (Event) {i, q[i]};
    }
    sort(y + 1, y + 1 + Y);
    Y = unique(y + 1, y + 1 + Y) - y - 1;
    sort(e + 1, e + 1 + E);

    i64 s = 0, ds = 0;
    for (int i = 1; i <= E; i ++) {
        if (e[i].x > 0) {
            i64 dx = e[i].x - e[i - 1].x;
            i64 len = segment_query(1, 1, Y, -e[i].x, e[i].x);
            if (e[i - 1].x) {
                int tu = segment_query(1, 1, Y, e[i].x - 1, e[i].x);
                int td = segment_query(1, 1, Y, -e[i].x, -e[i].x + 1);
                ds = (len + len - (td + tu) * dx) * dx >> 1;
            } else {
                ds = len * len >> 2;
            }
            s += ds;
        }
        if (e[i].ty > Q) {
            int k = e[i].ty - Q;
            segment_modify(1, 1, Y, a[k][1], a[k][3], 1);
        } else if (e[i].ty < -Q) {
            int k = -e[i].ty - Q;
            segment_modify(1, 1, Y, a[k][1], a[k][3], -1);
        } else if (1 <= e[i].ty && e[i].ty <= Q) {
            ans[e[i].ty] += s;
        }
    }
}
void rotate() {
    for (int i = 1; i <= N; i ++) {
        int t = a[i][0];
        a[i][0] = -a[i][3];
        a[i][3] = a[i][2];
        a[i][2] = -a[i][1];
        a[i][1] = t;
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i][0] = read_int();
        a[i][1] = read_int();
        a[i][2] = read_int();
        a[i][3] = read_int();
        swap(a[i][0], a[i][0] > a[i][2] ? a[i][2] : a[i][0]);
        swap(a[i][1], a[i][1] > a[i][3] ? a[i][3] : a[i][1]);
        a[i][0] = a[i][0] * 2 - 1;
        a[i][1] = a[i][1] * 2 - 1;
        a[i][2] = a[i][2] * 2 + 1;
        a[i][3] = a[i][3] * 2 + 1;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < 4; j ++) {
            X = max(X, abs(a[i][j]));
        }
    }
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        q[i] = read_int() * 2 + 1;
    }
    for (int j = 0; j < 4; j ++) {
        solve();
        rotate();
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%lld\n", ans[i] >> 2);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
