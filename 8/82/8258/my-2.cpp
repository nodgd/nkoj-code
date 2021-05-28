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
struct Point {
    int x, y;
    Point operator - (const Point &b) const {
        return (Point) {x - b.x, y - b.y};
    }
    int operator * (const Point &b) const {
        return x * b.y - y * b.x;
    }
} p[MAX_N], kd, ku;

int c[MAX_N], f[MAX_N];

int main() {
    T = read_int();
    for (; T --; ) {
        N = read_int();
        kd.y = read_int(), kd.x = read_int();
        ku.y = read_int(), ku.x = read_int();
        for (int i = 1; i <= N; i ++) {
            p[i].x = read_int(), p[i].y = read_int();
        }
        sort(p + 1, p + 1 + N, [] (const Point &a, const Point &b) {
            return a.y < b.y || a.y == b.y && a.x > b.x;
        });
        for (int i = 1; i <= N; i ++) {
            if (kd * p[i] > 0 && p[i] * ku > 0) {
                f[i] = 1;
                for (int j = 1; j < i; j ++) {
                    Point t = p[i] - p[j];
                    if (kd * t > 0 && t * ku > 0) {
                        f[i] = max(f[i], f[j] + 1);
                    }
                }       
            } else {
                f[i] = -1e9;
            }
            printf("(%d,%d) f=%d\n", p[i].x, p[i].y, f[i]);
            ans = max(ans, f[i]);
        }
        printf("%d\n", ans);
        return 0;
    }
    return 0;
}