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
int ai[MAX_N], nc, c[MAX_N];

inline f64 check_cross(int i, int j, int k) {
    return (a[j].s - a[i].s) * (a[k].t - a[i].t) - (a[k].s - a[i].s) * (a[j].t - a[i].t);
}
inline f64 check_slope(int i, int j, i64 k) {
    return (a[j].t - a[i].t) - k * (a[j].s - a[i].s);
}
void solve(int L, int R) {
    if (L == R) {
        a[L].t = a[L].f - a[L].s * a[L].x;
        return;
    }
    int Mid = L + R >> 1;
    solve(L, Mid);
    nc = 0;
    for (int i = L; i <= Mid; i ++) {
        if (a[ai[i]].r) {
            for (; nc > 1 && check_cross(c[nc - 1], c[nc], ai[i]) <= 0; nc --);
            c[++ nc] = ai[i];
        }
    }
    for (int j = Mid + 1; j <= R; j ++) {
        for (; nc > 1 && check_slope(c[nc - 1], c[nc], -a[j].x) >= 0; nc --);
        int ii = c[nc];
        a[j].f = min(a[j].f, a[ii].t + a[ii].s * a[j].x + a[j].v);
    }
    solve(Mid + 1, R);
    for (int i = L, j = Mid + 1, k = L; k <= R; ) {
        if (i <= Mid && (j > R || a[ai[i]].s < a[ai[j]].s)) {
            c[k ++] = ai[i ++];
        } else {
            c[k ++] = ai[j ++];
        }
    }
    for (int i = L; i <= R; i ++) {
        ai[i] = c[i];
    }
}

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
        ai[i] = i;
    }
    a[1].f = a[1].v;
    solve(1, N);
    f64 ans = 1e32;
    for (int i = 1; i <= N; i ++) {
        printf("i=%d, f=%.3lf\n",  i, a[i].f);
        if (a[i].x + a[i].r >= M) {
            ans = min(ans, a[i].f);
        }
    }
    printf("%.3lf\n", (double) ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}