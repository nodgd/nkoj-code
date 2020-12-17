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

const int MAX_N = 2500 + 5;

int N, M, ans;
int a[MAX_N], l[MAX_N], u[MAX_N], r[MAX_N], f[2][MAX_N], g[2][MAX_N];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        for (register int j = 1; j <= M; j ++) {
            a[j] = read_int();
            l[j] = a[j] ? 0 : l[j - 1] + 1;
            f[i & 1][j] = a[j] ? min(f[~i & 1][j - 1], min(l[j - 1], u[j])) + 1 : 0;
            ans = max(ans, f[i & 1][j]);
        }
        for (register int j = M; j >= 1; j --) {
            r[j] = a[j] ? 0 : r[j + 1] + 1;
            g[i & 1][j] = a[j] ? min(g[~i & 1][j + 1], min(r[j + 1], u[j])) + 1 : 0;
            ans = max(ans, g[i & 1][j]);
            u[j] = a[j] ? 0 : u[j] + 1;
        }
    }
    printf("%d\n", ans);
    return 0;
}