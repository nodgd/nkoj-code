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

const int MAX_N = 200000 + 5;

int N;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
i64 f[MAX_N][2], g[MAX_N][2], sg[2], n[2];

void dp(int u, int fa, int dep) {
    f[u][0] = 1;
    n[dep & 1] ++;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dp(v, u, dep + 1);
            sg[0] += g[u][0] * f[v][1] + f[u][0] * f[v][1] + f[u][0] * g[v][1];
            sg[0] += g[u][1] * f[v][0] + f[u][1] * f[v][0] + f[u][1] * g[v][0];
            sg[1] += g[u][0] * f[v][0] + f[u][0] * f[v][0] + f[u][0] * g[v][0];
            sg[1] += g[u][1] * f[v][1] + f[u][1] * f[v][1] + f[u][1] * g[v][1];
            g[u][0] += g[v][1] + f[v][1];
            g[u][1] += g[v][0] + f[v][0];
            f[u][0] += f[v][1];
            f[u][1] += f[v][0];
        }
    }
    // printf("u=%d, f=%lld,%lld,g=%lld,%lld\n", u, f[u][0], f[u][1], g[u][0], g[u][1]);
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dp(1, 0, 0);
    // printf("sg=%lld,%lld\n", sg[0], sg[1]);
    // printf("n=%lld,%lld\n", n[0], n[1]);
    i64 ans = 0;
    ans += sg[0] >> 1;
    ans += sg[1] + n[0] * n[1] >> 1;
    printf("%lld\n", ans);
    return 0;
}