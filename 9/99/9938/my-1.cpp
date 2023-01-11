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
const i64 INF64 = 1e18;
typedef i64 Matrix[3][3];

int N, Q, K, LG;
i64 a[MAX_N][2];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int dep[MAX_N], f[MAX_N][22];
Matrix g[MAX_N][20];

void mul(Matrix &c, const Matrix &a, const Matrix &b, int n, int d, int m) {
    static Matrix cc;
    for (int i = 0; i < n; i ++) {
        cc[i][0] = INF64;
        cc[i][1] = INF64;
        cc[i][2] = INF64;
    }
    for (int i = 0; i < n; i ++) {
        for (int j = 0; j < d; j ++) {
            cc[i][0] = min(cc[i][0], a[i][j] + b[j][0]);
            cc[i][1] = min(cc[i][1], a[i][j] + b[j][1]);
            cc[i][2] = min(cc[i][2], a[i][j] + b[j][2]);
        }
    }
    for (int i = 0; i < n; i ++) {
        c[i][0] = cc[i][0];
        c[i][1] = cc[i][1];
        c[i][2] = cc[i][2];
    }
}
void dfs_init(int u, int fa) {
    f[u][0] = fa, dep[u] = dep[fa] + 1;
    if (1) {
        Matrix &g0 = g[u][0];
        g0[0][0] = a[fa][0];
        if (K >= 2) {
            g0[0][1] = 0;
            g0[1][0] = a[fa][0];
            g0[1][1] = INF64;
        }
        if (K >= 3) {
            g0[0][2] = INF64;
            g0[1][1] = a[fa][1];
            g0[1][2] = 0;
            g0[2][0] = a[fa][0];
            g0[2][1] = INF64;
            g0[2][2] = INF64;
        }
    }
    for (int j = 1, v; ; j ++) {
        f[u][j] = f[v = f[u][j - 1]][j - 1];
        if (!f[u][j]) break;
        LG = max(LG, j);
        mul(g[u][j], g[u][j - 1], g[v][j - 1], K, K, K);
    }
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_init(v, u);
        }
    }
}
int get_lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int j = LG; j >= 0; j --) {
        if (dep[x] - dep[y] >= 1 << j) {
            x = f[x][j];
        }
    }
    if (x == y) return x;
    for (int j = LG; j >= 0; j --) {
        if (f[x][j] != f[y][j]) {
            x = f[x][j];
            y = f[y][j];
        }
    }
    return f[x][0];
}
void jump_up(int x, int y, Matrix &gx) {
    gx[0][0] = a[x][0];
    gx[0][1] = gx[0][2] = INF64;
    for (int j = LG; j >= 0; j --) {
        if (dep[x] - dep[y] >= 1 << j) {
            mul(gx, gx, g[x][j], 1, K, K);
            x = f[x][j];
        }
    }
}

int main() {
    N = read_int(), Q = read_int(), K = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i][0] = read_int();
        a[i][1] = INF64;
    }
    for (int i = 1, j = 2; i < N; i ++) {
        int x = read_int(), y = read_int();
        a[x][1] = min(a[x][1], a[y][0]);
        a[y][1] = min(a[y][1], a[x][0]);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_init(1, 0);
    for (; Q --; ) {
        int u = read_int(), v = read_int(), x = get_lca(u, v);
        Matrix gu, gv;
        jump_up(u, x, gu);
        jump_up(v, x, gv);
        i64 ans = INF64;
        ans = min(ans, gu[0][0] + gv[0][0] - a[x][0]);
        if (K >= 2) {
            ans = min(ans, gu[0][1] + gv[0][1]);
        }
        if (K >= 3) {
            ans = min(ans, gu[0][1] + gv[0][2]);
            ans = min(ans, gu[0][2] + gv[0][1]);
        }
        printf("%lld\n", ans);
    }
    return 0;
}