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

typedef double f64;
const int MAX_N = 200000 + 5;

int N;
struct Point {
    int x, y;
} p[MAX_N];
f64 ans[MAX_N];

inline f64 get_dis(const Point &a, const Point &b) {
    return sqrt(1ll * (a.x - b.x) * (a.x - b.x) + 1ll * (a.y - b.y) * (a.y - b.y));
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        p[i].x = read_int(), p[i].y = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1; j <= N; j ++) {
            f64 d = get_dis(p[i], p[j]);
            ans[i] += d, ans[j] += d;
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%.4lf\n", ans[i]);
    }
    return 0;
}