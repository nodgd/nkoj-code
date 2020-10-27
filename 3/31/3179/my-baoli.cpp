#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef double f64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_i64() {
    i64 x = 0;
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

const int MAX_N = 5000000 + 5;

int N;
i64 M;
struct Station {
    i64 x, r, v;
    f64 s, t, f;
} a[MAX_N];

int main() {
    N = read_i64();
    M = read_i64();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_i64();
        a[i].r = read_i64();
        assert(a[i].r);
        a[i].s = pow(a[i].r, -0.5) * 0.5;
        a[i].v = read_i64();
        a[i].f = 1e32;
    }
    a[1].f = a[1].v;
    for (int i = 2; i <= N; i ++) {
        f64 t = 1e32;
        for (int j = i - 1; j >= 1; j --) {
            f64 tmp = a[j].f + (a[i].x - a[j].x) * a[j].s;
            t = t > tmp ? tmp : t;
        }
        a[i].f = t + a[i].v;
    }
    f64 ans = 1e32;
    for (int i = 1; i <= N; i ++) {
        if (a[i].x < M && a[i].x + a[i].r >= M) {
            ans = min(ans, a[i].f);
        }
    }
    printf("%.3lf\n", (double) ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}