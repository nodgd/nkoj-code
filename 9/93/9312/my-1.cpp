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
const int MAX_N = 250000 + 5;

int N, K, K_;
int Y, s[MAX_N], yl[MAX_N], yr[MAX_N];
i64 vy[MAX_N], dis[MAX_N];
struct Point {
    i64 x, y;
    inline bool operator < (const Point &t) const {
        return y < t.y || y == t.y && x < t.x;
    }
} p[MAX_N], q[MAX_N];

inline void bit__clear() {
    for (int j = 1; j <= Y; j ++) s[j] = 0;
}
inline void bit__add(int p, int v) {
    for (int j = p; j <= Y; j += j & -j) s[j] += v;
}
inline int bit__sum(int l, int r) {
    int res = 0;
    for (int j = r; j >= 1; j -= j & -j) res += s[j];
    for (int j = l; j >= 1; j -= j & -j) res -= s[j];
    return res;
}

void init_range(i64 d) {
    for (int i = 1, j = 1; i <= N; i ++) {
        for (i64 y = q[i].y + d; j <= Y && vy[j] <= y; j ++);
        yr[q[i].x] = j - 1;
    }
    for (int i = 1, j = 1; i <= N; i ++) {
        for (i64 y = q[i].y - d; j <= Y && vy[j] < y; j ++);
        yl[q[i].x] = j - 1;
    }
}
int calcul_count(i64 d) {
    init_range(d);
    bit__clear();
    int res = 0;
    for (int i = 1, j = 1; i <= N; i ++) {
        for (; j < i && p[i].x - p[j].x > d; j ++) {
            bit__add(p[j].y, -1);
        }
        res += bit__sum(yl[i], yr[i]);
        bit__add(p[i].y, 1);
        if (res >= K) break;
    }
    return res;
}
int main() {
    N = read_int(), K = read_int();
    for (int i = 1; i <= N; i ++) {
        i64 x = read_int(), y = read_int();
        p[i].x = x + y, p[i].y = y - x;
    }
    sort(p + 1, p + 1 + N, [] (const Point &a, const Point &b) {
        return a.x < b.x || a.x == b.x && a.y < b.y;
    });
    for (int i = 1; i <= N; i ++) {
        q[i].y = p[i].y, q[i].x = i;
    }
    sort(q + 1, q + 1 + N, [] (const Point &a, const Point &b) {
        return a.y < b.y || a.y == b.y && a.x < b.x;
    });
    for (int i = 1; i <= N; i ++) {
        if (i == 1 || q[i].y != q[i - 1].y) {
            vy[++ Y] = q[i].y;
        }
    }
    for (int i = 1; i <= N; i ++) {
        p[i].y = lower_bound(vy + 1, vy + 1 + Y, p[i].y) - vy;
    }
    i64 l = 0, r = 5e9;
    while (l < r) {
        i64 m = l + r >> 1;
        if (calcul_count(m) < K) {
            l = m + 1;
        } else {
            r = m;
        }
    }
    init_range(l);
    set<Point> s;
    for (int i = 1, j = 1; i <= N; i ++) {
        p[i].y = vy[p[i].y];
        for (; j < i && p[i].x - p[j].x >= l; j ++) {
            s.erase(p[j]);
        }
        auto it0 = s.lower_bound((Point) {p[i].x - l + 1, p[i].y - l + 1});
        auto it1 = s.upper_bound((Point) {p[i].x, p[i].y + l - 1});
        for (auto it = it0; it != it1; it ++) {
            dis[++ K_] = max(p[i].x - it->x, abs(p[i].y - it->y));
        }
        s.insert(p[i]);
    }
    for (; K_ < K; dis[++ K_] = l);
    sort(dis + 1, dis + 1 + K);
    for (int i = 1; i <= K; i ++) {
        printf("%lld\n", dis[i]);
    }
    return 0;
}