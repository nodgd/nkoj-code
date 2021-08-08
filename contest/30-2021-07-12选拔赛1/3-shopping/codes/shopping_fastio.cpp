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
const int MAX_N = 500000 + 5;
const i64 INF64 = 1e18;

int N;
int a[MAX_N], siz[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
i64 f[MAX_N][2];
int n01, n10;
i64 fm, f00, f11, f01[MAX_N], f10[MAX_N];

void dfs_solve(int u, int fa) {
    siz[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_solve(v, u);
            siz[u] += siz[v];
        }
    }
    fm = f00 = f11 = 0, n01 = n10 = 0;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            if (siz[v] & 1) {
                if (f[v][0] <= f[v][1]) {
                    fm += f[v][0], f01[++ n01] = f[v][1] - f[v][0];
                } else {
                    fm += f[v][1], f10[++ n10] = f[v][0] - f[v][1];
                }
            } else {
                if (f[v][0] <= f[v][1]) {
                    fm += f[v][0], f00 += f[v][1] - f[v][0];
                } else {
                    fm += f[v][1], f11 += f[v][0] - f[v][1];
                }
            }
        }
    }
    if (n01 == 0 && n10 == 0) {
        f[u][1] = fm + f11;
        f[u][0] = a[u] + fm + f00;
    } else {
        f[u][1] = fm;
        if (n01 > n10 + 1) {
            int k = n01 - n10 >> 1;
            nth_element(f01 + 1, f01 + k, f01 + n01 + 1);
            for (int j = 1; j <= k; j ++) f[u][1] += f01[j];
        } else if (n01 < n10) {
            int k = n10 - n01 + 1 >> 1;
            nth_element(f10 + 1, f10 + k, f10 + n10 + 1);
            for (int j = 1; j <= k; j ++) f[u][1] += f10[j];
        }
        f[u][0] = a[u] + fm;
        if (n10 > n01 + 1) {
            int k = n10 - n01 >> 1;
            nth_element(f10 + 1, f10 + k, f10 + n10 + 1);
            for (int j = 1; j <= k; j ++) f[u][0] += f10[j];
        } else if (n10 < n01) {
            int k = n01 - n10 + 1 >> 1;
            nth_element(f01 + 1, f01 + k, f01 + n01 + 1);
            for (int j = 1; j <= k; j ++) f[u][0] += f01[j];
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 2, j = 1; i <= N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_solve(1, 0);
    printf("%lld\n", f[1][0]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}