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

int T, N, X, Y, ans;
int ka, kb, kc, kd;
struct Point {
    int x, y;
} p[MAX_N];
int xr[MAX_N], c[MAX_N], f[MAX_N];

int main() {
    T = read_int();
    for (; T --; ) {
        N = read_int();
        ka = read_int(), kb = read_int();
        kc = read_int(), kd = read_int();
        for (int i = 1; i <= N; i ++) {
            int x = read_int(), y = read_int();
            p[i].x = x * kc - y * kd;
            p[i].y = kb * y - ka * x;
        }
        sort(p + 1, p + 1 + N, [] (const Point &a, const Point &b) {
            return a.y < b.y || a.y == b.y && a.x > b.x;
        });
        for (int i = 1; i <= N; i ++) xr[i] = p[i].x;
        sort(xr + 1, xr + 1 + N);
        X = unique(xr + 1, xr + 1 + N) - xr - 1;
        for (int i = 1; i <= N; i ++) c[i] = 0;
        ans = 0;
        for (int i = 1; i <= N; i ++) {
            int x = lower_bound(xr + 1, xr + 1 + X, p[i].x) - xr;
            if (p[i].x > 0 && p[i].y > 0) {
                f[i] = 0;
                for (int j = x - 1; j >= 1; j -= j & -j) f[i] = max(f[i], c[j]);
                f[i] += 1;
                for (int j = x; j <= X; j += j & -j) c[j] = max(c[j], f[i]);
            } else {
                f[i] = -1e9;
            }
            ans = max(ans, f[i]);
        }
        printf("%d\n", ans);
    }
    return 0;
}