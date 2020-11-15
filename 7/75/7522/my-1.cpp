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
const int INF32 = 1e9;

int n, m, N;
int a[MAX_N], b[MAX_N], d[MAX_N], f[MAX_N];
int nc, c[MAX_N], id[MAX_N], id_[MAX_N];

inline int check_cross(int i, int j, int k) {
    i64 t = 1ll * (b[j] - b[i]) * (d[k] - d[j]) - (b[k] - b[i]) * (d[j] - d[i]);
    return t > 0 ? 1 : t < 0 ? -1 : 0;
}

inline void solve_update(int i, int j) {
    f[i] = max(f[i)
}
void solve_y1(int x, int yl, int yr) {
    if (yl == yr) {
        int i = (x - 1) * m + yl;
        d[i] = f[i] - (x + yl) * b[i];
    } else {
        int ym = yl + yr >> 1;
        solve_y1(x, yl, ym);
        nc = 0;
        for (int y = yl; y <= ym; y ++) {
            int i = id[(x - 1) * m + y];
            for (; nc > 1 && check_cross(c[nc - 1], c[nc], i) >= 0; nc --);
            c[++ nc] = i;
        }
        for (int y = yr; y > ym; y --) {
            for (; nc > 1 && check_slope(c[nc - 1], c[nc], i) <= 0; nc --);
            solve_update((x - 1) * m + y, c[nc]);
        }
        solve_y1(x, ym + 1, yr);
        for (int i = yl, j = ym + 1, k = yl; k <= yr; ) {
            if (i <= ym && (j > yr || b[id[i]] <= b[id[j]])) {
                id_[k ++] = id[i ++];
            } else {
                id_[k ++] = id[j ++];
            }
        }
        for (int i = yl; i <= yr; i ++) {
            id[i] = id_[i];
        }
    }
}
void solve_y2(int xl, int xm, int xr, int yl, int yr) {
    if (yl == yr) {
        
    } else {
        
    }
}
void solve_x(int xl int xr) {
    if (xl == xr) {
        solve_y1(xl, 1, m);
    } else {
        int xm = xl + xr >> 1;
        solve_x(xl, xm);
        solve_y2(xl, xm, xr, 1, m);
        solve_x(xm + 1, xr);
    }
}

int main() {
    n = read_int();
    m = read_int();
    N = n * m;
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        id[i] = i;
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = read_int();
        f[i] = -INF32;
    }
    solve_x(1, n);
    printf("%d\n", f[N]);
    return 0;
}