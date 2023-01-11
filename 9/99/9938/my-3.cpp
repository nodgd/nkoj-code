#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(i64 x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 200000 + 5;
const i64 INF64 = 1e18;

int N, Q, K;
i64 a[MAX_N][2], ans[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int qlast[MAX_N], qy[MAX_N << 1], qnext[MAX_N << 1];
int P, plast[MAX_N], pk[MAX_N], pnext[MAX_N];
int fath[MAX_N];
i64 g[MAX_N][3][3];

inline i64 min(i64 a, i64 b, i64 c) {
    a = a > b ? b : a;
    a = a > c ? c : a;
    return a;
}

namespace K1 {
    int get_fath(int x) {
        return x == fath[x] ? x : fath[x] = get_fath(fath[x]);
    }
    void dfs_solve(int u, int fa) {
        fath[u] = u;
        a[u][1] = a[fa][1] + a[u][0];
        for (int j = qlast[u], v; j; j = qnext[j]) {
            if (fath[v = qy[j]]) {
                int x = get_fath(v);
                ans[j >> 1] = a[v][1] + a[u][1] - a[x][1] * 2 + a[x][0];
            }
        }
        for (int j = elast[u], v; j; j = enext[j]) {
            if ((v = ey[j]) != fa) {
                dfs_solve(v, u);
                fath[v] = u;
            }
        }
    }
}

namespace K2 {
    void mul_eq(i64 a[3], const i64 b[][3]) {
        i64 c[2] = {INF64, INF64};
        #define C(j) c[j] = min(a[0] + b[0][j], a[1] + b[1][j]);
        C(0); C(1);
        #undef C
        a[0] = c[0], a[1] = c[1];
    }
    void mul_eq(i64 a[][3], const i64 b[][3]) {
        i64 c[2][2] = {INF64, INF64, INF64, INF64};
        #define C(i, j) c[i][j] = min(a[i][0] + b[0][j], a[i][1] + b[1][j])
        C(0, 0); C(0, 1);
        C(1, 0); C(1, 1);
        #undef C
        a[0][0] = c[0][0], a[0][1] = c[0][1];
        a[1][0] = c[1][0], a[1][1] = c[1][1];
    }
    void init_matrix(int u, int fa) {
        g[u][0][0] = a[fa][0];
        g[u][0][1] = 0;
        g[u][1][0] = a[fa][0];
        g[u][1][1] = INF64;
    }
    int get_fath(int x) {
        if (x != fath[x]) {
            int y = fath[x];
            fath[x] = get_fath(y);
            if (fath[x] != y) {
                mul_eq(g[x], g[y]);
            }
        }
        return fath[x];
    }
    void dfs_solve(int u, int fa) {
        fath[u] = u;
        for (int j = qlast[u], v; j; j = qnext[j]) {
            if (fath[v = qy[j]]) {
                int x = get_fath(v);
                P ++, pk[P] = j >> 1, pnext[P] = plast[x], plast[x] = P;
            }
        }
        for (int j = elast[u], v; j; j = enext[j]) {
            if ((v = ey[j]) != fa) {
                dfs_solve(v, u);
                fath[v] = u;
                init_matrix(v, u);
            }
        }
        i64 gx[3], gy[3];
        for (int j = plast[u]; j; j = pnext[j]) {
            int k = pk[j], x = qy[k << 1 | 1], y = qy[k << 1];
            get_fath(x), get_fath(y);
            gx[0] = a[x][0], gx[1] = INF64;
            if (x != u) mul_eq(gx, g[x]);
            gy[0] = a[y][0], gy[1] = INF64;
            if (y != u) mul_eq(gy, g[y]);
            ans[k] = min(gx[0] + gy[0] - a[u][0], gx[1] + gy[1]);
        }
    }
}
namespace K3 {
    void mul_eq(i64 a[3], const i64 b[][3]) {
        i64 c[3] = {INF64, INF64, INF64};
        #define C(j) c[j] = min(a[0] + b[0][j], a[1] + b[1][j], a[2] + b[2][j]);
        C(0); C(1); C(2);
        #undef C
        a[0] = c[0], a[1] = c[1], a[2] = c[2];
    }
    void mul_eq(i64 a[][3], const i64 b[][3]) {
        i64 c[3][3] = {INF64, INF64, INF64, INF64, INF64, INF64, INF64, INF64, INF64};
        #define C(i, j) c[i][j] = min(a[i][0] + b[0][j], a[i][1] + b[1][j], a[i][2] + b[2][j])
        C(0, 0); C(0, 1); C(0, 2);
        C(1, 0); C(1, 1); C(1, 2);
        C(2, 0); C(2, 1); C(2, 2);
        #undef C
        a[0][0] = c[0][0], a[0][1] = c[0][1], a[0][2] = c[0][2];
        a[1][0] = c[1][0], a[1][1] = c[1][1], a[1][2] = c[1][2];
        a[2][0] = c[2][0], a[2][1] = c[2][1], a[2][2] = c[2][2];
    }
    void init_matrix(int u, int fa) {
        g[u][0][0] = a[fa][0];
        g[u][0][1] = 0;
        g[u][0][2] = INF64;
        g[u][1][0] = a[fa][0];
        g[u][1][1] = a[fa][1];
        g[u][1][2] = 0;
        g[u][2][0] = a[fa][0];
        g[u][2][1] = INF64;
        g[u][2][2] = INF64;
    }
    int get_fath(int x) {
        if (x != fath[x]) {
            int y = fath[x];
            fath[x] = get_fath(y);
            if (fath[x] != y) {
                mul_eq(g[x], g[y]);
            }
        }
        return fath[x];
    }
    void dfs_solve(int u, int fa) {
        fath[u] = u;
        for (int j = qlast[u], v; j; j = qnext[j]) {
            if (fath[v = qy[j]]) {
                int x = get_fath(v);
                P ++, pk[P] = j >> 1, pnext[P] = plast[x], plast[x] = P;
            }
        }
        for (int j = elast[u], v; j; j = enext[j]) {
            if ((v = ey[j]) != fa) {
                dfs_solve(v, u);
                fath[v] = u;
                init_matrix(v, u);
            }
        }
        i64 gx[3], gy[3];
        for (int j = plast[u]; j; j = pnext[j]) {
            int k = pk[j], x = qy[k << 1 | 1], y = qy[k << 1];
            get_fath(x), get_fath(y);
            gx[0] = a[x][0], gx[1] = gx[2] = INF64;
            if (x != u) mul_eq(gx, g[x]);
            gy[0] = a[y][0], gy[1] = gy[2] = INF64;
            if (y != u) mul_eq(gy, g[y]);
            ans[k] = min(gx[0] + gy[0] - a[u][0], gx[1] + gy[1]);
            ans[k] = min(ans[k], gx[1] + gy[2], gx[2] + gy[1]);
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
    if (K == 1) {
        K1::dfs_solve(1, 0);
    } else if (K == 2) {
        K2::dfs_solve(1, 0);
    } else {
        K3::dfs_solve(1, 0);
    }
    for (int i = 1; i <= Q; i ++) {
        write_int(ans[i]), write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}