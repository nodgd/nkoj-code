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

int N, Y, D;
struct Point {
    int x, y, d;
    inline void read() {
        int x_ = read_int(), y_ = read_int();
        x = x_ - y_, y = x_ + y_, Y = max(Y, y);
    }
    inline bool operator < (const Point &p) const {
        return d < p.d || d == p.d && x < p.x;
    }
} a[MAX_N], b[MAX_N];

int c[MAX_N << 1];
long long ans1, ans2, ans3;

inline void bit__modify(int y, int d) {
    for (register int j = y; j <= Y; j += j & -j) c[j] += d;
}
inline int bit__query(int y) {
    int t = 0;
    y = min(y, Y);
    for (register int j = y; j >= 1; j -= j & -j) t += c[j];
    return t;
}

int main() {
    N = read_int(), D = read_int();
    for (int i = 1; i <= N; i ++) a[i].read();
    for (int i = 1; i <= N; i ++) b[i].read();
    sort(a + 1, a + 1 + N), sort(b + 1, b + 1 + N);
    for (int i = 1, j = 1; i <= N; i ++) {
        for (; j <= N && b[j].x <= a[i].x + D; j ++) {
            bit__modify(b[j].y, 1);
        }
        a[i].d += bit__query(a[i].y + D);
        a[i].d -= bit__query(a[i].y - D - 1);
    }
    for (int i = 1; i <= Y; i ++) c[i] = 0;
    for (int i = 1, j = 1; i <= N; i ++) {
        for (; j <= N && b[j].x < a[i].x - D; j ++) {
            bit__modify(b[j].y, 1);
        }
        a[i].d -= bit__query(a[i].y + D);
        a[i].d += bit__query(a[i].y - D - 1);
    }
    for (int i = 1; i <= Y; i ++) c[i] = 0;
    for (int i = 1, j = 1; i <= N; i ++) {
        for (; j <= N && a[j].x <= b[i].x + D; j ++) {
            bit__modify(a[j].y, 1);
        }
        b[i].d += bit__query(b[i].y + D);
        b[i].d -= bit__query(b[i].y - D - 1);
    }
    for (int i = 1; i <= Y; i ++) c[i] = 0;
    for (int i = 1, j = 1; i <= N; i ++) {
        for (; j <= N && a[j].x < b[i].x - D; j ++) {
            bit__modify(a[j].y, 1);
        }
        b[i].d -= bit__query(b[i].y + D);
        b[i].d += bit__query(b[i].y - D - 1);
    }
    for (int i = 1; i <= Y; i ++) c[i] = 0;
    for (int i = 1; i <= N; i ++) a[i].d = N - a[i].d;
    sort(a + 1, a + 1 + N), sort(b + 1, b + 1 + N);
    for (int i = 1; i <= N; i ++) {
        ans1 += 1ll * (N - i) * a[i].d;
        ans1 += 1ll * (N - i) * b[i].d;
        ans2 += (i - 1ll) * a[i].d;
        ans2 += (i - 1ll) * b[i].d;
        ans3 += (N - b[i].d) * (N - b[i].d - 1ll) >> 1;
        ans3 += (N - a[i].d) * (N - a[i].d - 1ll) >> 1;
    }
    printf("%lld %lld\n", ans1 - ans3, ans2 - ans3);
    return 0;
}