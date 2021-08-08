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
const int INF32 = 1e9;

struct Point {
    int x, y;
    Point(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}
};
int cmp_xl(const Point &a, const Point &b) { return a.x < b.x || a.x == b.x && a.y < b.y; }
int cmp_yr(const Point &a, const Point &b) { return a.y < b.y || a.y == b.y && a.x > b.x; }
int cmp_xr(const Point &a, const Point &b) { return a.x > b.x || a.x == b.x && a.y > b.y; }
int cmp_yl(const Point &a, const Point &b) { return a.y > b.y || a.y == b.y && a.x < b.x; }
int(*cmp[4])(const Point &a, const Point &b) = { cmp_xl, cmp_yr, cmp_xr, cmp_yl };
bool is_null(const Point &a) { return a.x == 0 || a.x == INF32 || a.y == 0 || a.y == INF32; }
void ucmp(Point &a, const Point &b, int d) { if (is_null(a) || cmp[d](b, a)) a = b; }

int N;
Point a[MAX_N];
int X, Y, ax[MAX_N], ay[MAX_N];
typedef vector<Point> Node;
Node sg[4][MAX_SEG];
i64 ans;

void segment_insert(int d, int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        if (d == 0) sg[d][i].push_back(Point(mv, ml - 1));
        if (d == 1) sg[d][i].push_back(Point(mr + 1, mv));
        if (d == 2) sg[d][i].push_back(Point(mv, mr + 1));
        if (d == 3) sg[d][i].push_back(Point(ml - 1, mv));
        return;
    }
    if (ml <= l + r >> 1) segment_insert(d, i << 1, l, l + r >> 1, ml, mr, mv);
    if (l + r + 2 >> 1 <= mr) segment_insert(d, i << 1 | 1, l + r + 2 >> 1, r, ml, mr, mv);
}
void segment_sort(int d, int i, int l, int r) {
    sort(sg[d][i].begin(), sg[d][i].end(), cmp[d]);
    if (l < r) 
    segment_sort(d, i << 1, l, l + r >> 1),
    segment_sort(d, i << 1 | 1, l + r + 2 >> 1, r);
}
void segment_query(int d, int i, int l, int r, int qv, int ql, int qr, Point &res) {
    Node &s = sg[d][i];
    if (qv < l || qv > r);
    else if (d == 0) {
        int j = lower_bound(s.begin(), s.end(), Point(ql, 0), cmp[d]) - s.begin();
        if (j < (int)s.size() && s[j].x <= qr) ucmp(res, s[j], d);
    } else if (d == 1) {
        int j = lower_bound(s.begin(), s.end(), Point(INF32, ql), cmp[d]) - s.begin();
        if (j < (int)s.size() && s[j].y <= qr) ucmp(res, s[j], d);
    } else if (d == 2) {
        int j = lower_bound(s.begin(), s.end(), Point(qr, INF32), cmp[d]) - s.begin();
        if (j < (int)s.size() && s[j].x >= ql) ucmp(res, s[j], d);
    } else {
        int j = lower_bound(s.begin(), s.end(), Point(0, qr), cmp[d]) - s.begin();
        if (j < (int)s.size() && s[j].y >= ql) ucmp(res, s[j], d);
    }
    if (l < r) qv <= l + r >> 1 ? 
    segment_query(d, i << 1, l, l + r >> 1, qv, ql, qr, res) :
    segment_query(d, i << 1 | 1, l + r + 2 >> 1, r, qv, ql, qr, res);
}

void init_axis() {
    for (int i = 1; i <= N; i ++) ax[i] = a[i].x, ay[i] = a[i].y;
    sort(ax + 1, ax + 1 + N), sort(ay + 1, ay + 1 + N);
    X = unique(ax + 1, ax + 1 + N) - ax - 1;
    Y = unique(ay + 1, ay + 1 + N) - ay - 1;
    for (int i = 1; i <= N; i ++) {
        a[i].x = lower_bound(ax + 1, ax + 1 + X, a[i].x) - ax;
        a[i].y = lower_bound(ay + 1, ay + 1 + Y, a[i].y) - ay;
    }
}
void init_segment() {
    if (a[1].x != a[2].x) reverse(a + 2, a + 1 + N);
    a[0] = a[N], a[N + 1] = a[1];
    for (int i = 1; i <= N; i += 2) {
        int x = a[i].x, yl = min(a[i].y, a[i + 1].y), yr = max(a[i].y, a[i + 1].y);
        segment_insert(0, 1, 1, Y, yl + 1, yr, x);
        segment_insert(2, 1, 1, Y, yl, yr - 1, x);
        int y = a[i + 1].y, xl = min(a[i + 1].x, a[i + 2].x), xr = max(a[i + 1].x, a[i + 2].x);
        segment_insert(1, 1, 1, X, xl, xr - 1, y);
        segment_insert(3, 1, 1, X, xl + 1, xr, y);
    }
    for (int d = 0; d < 4; d ++) segment_sort(d, 1, 1, ~d & 1 ? Y : X);
}
void go_around() {
    Point a0(INF32, INF32), a1, u, v, w;
    for (int i = 1; i <= N; i ++) {
        if (cmp_xl(a[i], a0)) {
            u= a0 = a[i], v = a1 = a[i].y == a[i + 1].y ? a[i + 1] : a[i - 1];
        }
    }
    int d = 0;
    do {
        if (d == 0) {
            segment_query(0, 1, 1, Y, u.y, u.x + 1, v.x, w = Point()), d = 3;
            if (is_null(w)) segment_query(1, 1, 1, X, v.x, v.y, v.y, w = Point()), d = 0;
            if (is_null(w)) segment_query(2, 1, 1, Y, v.y, v.x, v.x, w = Point()), d = 1;
            ans -= 1ll * (ax[min(v.x, w.x)] - ax[u.x]) * ay[u.y];
            u.x = min(v.x, w.x), v = w;
        } else if (d == 1) {
            segment_query(1, 1, 1, X, u.x, u.y + 1, v.y, w = Point()), d = 0;
            if (is_null(w)) segment_query(2, 1, 1, Y, v.y, v.x, v.x, w = Point()), d = 1;
            if (is_null(w)) segment_query(3, 1, 1, X, v.x, v.y, v.y, w = Point()), d = 2;
            u.y = min(v.y, w.y), v = w;
        } else if (d == 2) {
            segment_query(2, 1, 1, Y, u.y, v.x, u.x - 1, w = Point()), d = 1;
            if (is_null(w)) segment_query(3, 1, 1, X, v.x, v.y, v.y, w = Point()), d = 2;
            if (is_null(w)) segment_query(0, 1, 1, Y, v.y, v.x, v.x, w = Point()), d = 3;
            ans += 1ll * (ax[u.x] - ax[max(v.x, w.x)]) * ay[u.y];
            u.x = max(v.x, w.x), v = w;
        } else {
            segment_query(3, 1, 1, X, u.x, v.y, u.y - 1, w = Point()), d = 2;
            if (is_null(w)) segment_query(0, 1, 1, Y, v.y, v.x, v.x, w = Point()), d = 3;
            if (is_null(w)) segment_query(1, 1, 1, X, v.x, v.y, v.y, w = Point()), d = 0;
            u.y = max(v.y, w.y), v = w;
        }
    } while (u.x != a0.x || u.y != a0.y);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int(), a[i].y = read_int();
    }
    init_axis();
    init_segment();
    go_around();
    printf("%lld\n", ans);
    return 0;
}