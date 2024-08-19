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

const int MAX_N = 500000 + 5;
const int P = 998244353;

int N, Vs, Vt;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], n, ver[MAX_N];
int c[15][15], cs[15][3], m, fm[15], f[MAX_N][3];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}
void dfs(int u, int fa) {
    fath[u] = fa;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs(v, u);
        }
    }
}
void dp(int u) {
    for (int j = elast[u], v; j; j = enext[j]) {
        if (fath[v = ey[j]] == u) {
            m ++, dp(v);
        }
    }
    fm[m = 0] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if (fath[v = ey[j]] == u) {
            int t0 = f[v][0], t1 = f[v][1];
            for (int i = ++ m; i >= 1; i --) {
                fm[i] = (1ll * fm[i] * t0 + 1ll * fm[i - 1] * t1) % P;
            }
            fm[0] = 1ll * fm[0] * t0 % P;
        }
    }
    for (int i = 0; i <= m; i ++) {
        f[u][0] = (f[u][0] + 1ll * fm[i] * cs[m - i][0]) % P;
        f[u][1] = (f[u][1] + 1ll * fm[i] * cs[m - i][1]) % P;
        f[u][2] = (f[u][2] + 1ll * fm[i] * cs[m - i][2]) % P;
        fm[i] = 0;
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1, j = 2; i <= N; i ++) {
        int x = read_int(), y = read_int();
        if (get_fath(x) == get_fath(y)) {
            Vs = x, Vt = y;
        } else {
            fath[get_fath(x)] = get_fath(y);
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
    }
    dfs(Vs, 0);
    c[0][0] = 1, cs[0][0] = 1;
    for (int i = 1; i <= 10; i ++) {
        c[i][0] = 1;
        for (int j = 1; j <= i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
        }
        for (int j = 0; j <= i; j ++) {
            cs[i][(333 - j) % 3] += c[i][j];
        }
    }
    for (int x = Vt, y; x; x = y) {
        y = fath[x], fath[x] = 0;
        dp(ver[++ n] = x);
    }
    int a[2][2] = {1, 0, 0, 1}, a1 = f[ver[1]][1];
    for (int i = 2; i <= n; i ++) {
        int *fi = f[ver[i]], c[2][2];
        int b[2][2] = {fi[0] + fi[1], fi[1] + fi[2], fi[0], fi[1]};
        c[0][0] = (1ll * a[0][0] * b[0][0] + 1ll * a[0][1] * b[1][0]) % P;
        c[0][1] = (1ll * a[0][0] * b[0][1] + 1ll * a[0][1] * b[1][1]) % P;
        c[1][0] = (1ll * a[1][0] * b[0][0] + 1ll * a[1][1] * b[1][0]) % P;
        c[1][1] = (1ll * a[1][0] * b[0][1] + 1ll * a[1][1] * b[1][1]) % P;
        a[0][0] = c[0][0], a[0][1] = c[0][1];
        a[1][0] = c[1][0], a[1][1] = c[1][1];
        a1 = 1ll * a1 * fi[1] % P;
    }
    int ans = 0, *f1 = f[ver[1]];
    ans = (ans + 1ll * (f1[0] + f1[1]) * a[0][0]) % P;
    ans = (ans + 1ll * f1[0] * a[0][1]) % P;
    ans = (ans + 1ll * (f1[1] + f1[2]) * a[1][0]) % P;
    ans = (ans + 1ll * f1[1] * a[1][1]) % P;
    ans = (ans - a1 + P) % P;
    printf("%d\n", ans);
    return 0;
}