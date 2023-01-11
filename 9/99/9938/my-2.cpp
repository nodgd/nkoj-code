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

int N, Q, K;
i64 a[MAX_N][2], ans[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int qlast[MAX_N], qy[MAX_N << 1], qnext[MAX_N << 1];
int P, plast[MAX_N], pk[MAX_N], pnext[MAX_N];
int fath[MAX_N];
Matrix g[MAX_N];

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
void init_matrix(int u, int fa) {
    if (!fa) {
        g[u][0][0] = 0;
        if (K >= 2) {
            g[u][0][1] = INF64;
            g[u][1][0] = INF64;
            g[u][1][1] = 0;
        }
        if (K >= 3) {
            g[u][0][2] = INF64;
            g[u][1][2] = INF64;
            g[u][2][0] = INF64;
            g[u][2][1] = INF64;
            g[u][2][2] = 0;
        }
    } else {
        g[u][0][0] = a[fa][0];
        if (K >= 2) {
            g[u][0][1] = 0;
            g[u][1][0] = a[fa][0];
            g[u][1][1] = INF64;
        }
        if (K >= 3) {
            g[u][0][2] = INF64;
            g[u][1][1] = a[fa][1];
            g[u][1][2] = 0;
            g[u][2][0] = a[fa][0];
            g[u][2][1] = INF64;
            g[u][2][2] = INF64;
        }
    }
}

int get_fath(int x) {
    if (x != fath[x]) {
        int y = fath[x];
        fath[x] = get_fath(y);
        if (fath[x] != y) {
            mul(g[x], g[x], g[y], K, K, K);
        }
    }
    return fath[x];
}
void dfs_solve(int u, int fa) {
    fath[u] = u;
    for (int j = qlast[u], v; j; j = qnext[j]) {
        if (fath[v = qy[j]]) {
            v = get_fath(v);
            P ++, pk[P] = j >> 1, pnext[P] = plast[v], plast[v] = P;
        }
    }
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_solve(v, u);
            fath[v] = u;
            init_matrix(v, u);
        }
    }
    Matrix gx, gy;
    for (int j = plast[u]; j; j = pnext[j]) {
        int k = pk[j], x = qy[k << 1 | 1], y = qy[k << 1];
        get_fath(x), get_fath(y);
        gx[0][0] = a[x][0], gx[0][1] = gx[0][2] = INF64;
        if (x != u) mul(gx, gx, g[x], 1, K, K);
        gy[0][0] = a[y][0], gy[0][1] = gy[0][2] = INF64;
        if (y != u) mul(gy, gy, g[y], 1, K, K);
        ans[k] = gx[0][0] + gy[0][0] - a[u][0];
        if (K >= 2) {
            ans[k] = min(ans[k], gx[0][1] + gy[0][1]);
        }
        if (K >= 3) {
            ans[k] = min(ans[k], gx[0][1] + gy[0][2]);
            ans[k] = min(ans[k], gx[0][2] + gy[0][1]);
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
    for (int i = 1, j = 2; i <= Q; i ++) {
        int x = read_int(), y = read_int();
        qy[j] = y, qnext[j] = qlast[x], qlast[x] = j ++;
        qy[j] = x, qnext[j] = qlast[y], qlast[y] = j ++;
    }
    dfs_solve(1, 0);
    for (int i = 1; i <= Q; i ++) {
        printf("%lld\n", ans[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}