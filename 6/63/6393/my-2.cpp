#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
const int MAX_N = 1000000 + 5;
const i64 INF64 = 999888999888999888ll;

char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
int N, a[MAX_N], z;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
i64 f[MAX_N][8];

inline char read_char() {
    return *(rp != rt ? rp : (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb)) ++;
}

inline int read_int() {
    int x = 0, flag = 0;
    char ch = read_char();
    while (ch < '0' || ch > '9') {
        flag |= ch =='-';
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

inline void maxeq(i64 &a, i64 b) {
    a = a < b ? b : a;
}

void dp(int u, int fa) {
    f[u][0] = a[u];
    f[u][1] = -INF64;
    f[u][2] = -INF64;
    f[u][3] = -INF64;
    f[u][4] = -INF64;
    f[u][5] = -INF64;
    f[u][6] = -INF64;
    i64 mf[9] = { -INF64, -INF64, -INF64, -INF64 };
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dp(v, u);
            maxeq(f[u][6], f[u][1] + f[v][3]);
            maxeq(f[u][6], f[u][4] + f[v][0]);
            maxeq(f[u][6], f[u][5] + f[v][0]);
            maxeq(f[u][6], f[u][3] + f[v][1]);
            maxeq(f[u][6], f[u][2] + f[v][2]);
            maxeq(f[u][6], f[v][4] + a[u]);
            maxeq(f[u][6], f[v][5] + a[u]);
            maxeq(f[u][6], f[v][6]);
            maxeq(f[u][1], f[v][0] + mf[0] + a[u]);
            maxeq(f[u][2], f[v][1] + mf[0] + a[u]);
            maxeq(f[u][2], f[v][0] + mf[1] + a[u]);
            maxeq(f[u][3], f[v][2] + mf[0] + a[u]);
            maxeq(f[u][3], f[v][0] + mf[2] + a[u]);
            maxeq(f[u][4], f[v][3] + mf[0] + a[u]);
            maxeq(f[u][4], f[v][0] + mf[3] + a[u]);
            maxeq(f[u][5], f[v][1] + mf[2] + a[u]);
            maxeq(f[u][5], f[v][2] + mf[1] + a[u]);
            maxeq(mf[0], f[v][0]);
            maxeq(mf[1], f[v][1]);
            maxeq(mf[2], f[v][2]);
            maxeq(mf[3], f[v][3]);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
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
    dp(1, 0);
    if (f[1][6] < -INF64 * 0.9) {
        printf("no solution\n");
    } else {
        printf("%lld\n", f[1][6]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}