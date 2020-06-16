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

const int MAX_N = 1000000 + 5;
const int MAX_SEG = 1 << 18 | 5;
const int INF32 = 999999999;

int N, M, Q, a[MAX_N];
int f[10], g[10];

void dp(int l, int r, int m) {
    for (int j = 1; j <= m; j ++) {
        f[j] = g[j] = -INF32;
    }
    f[0] = g[0] = 0;
    for (int i = l; i <= r; i ++) {
        for (int j = m; j >= 1; j --) {
            f[j] = max(f[j], g[j - 1]) + a[i];
            g[j] = max(g[j], f[j]);
        }
    }
}

int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    while (Q --) {
        int op = read_int();
        if (op <= 1) {
            int k = op ? read_int() : ++ N;
            int x = read_int();
            a[k] = x;
        } else {
            int l = read_int();
            int r = read_int();
            int m = read_int();
            dp(l, r, m);
            printf("%d\n", g[m]);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}