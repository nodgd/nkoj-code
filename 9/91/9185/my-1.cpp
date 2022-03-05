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

typedef double f64;
const int MAX_N = 200000 + 5;

int N, M;
int a[MAX_N], b[MAX_N];
f64 c[MAX_N], sc[MAX_N], f[MAX_N], ans;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], hei[MAX_N], son[MAX_N], dfn[MAX_N], dfn_;

void dfs_lcp_1(int u, int fa) {
    fath[u] = fa, hei[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_lcp_1(v, u);
            if (hei[u] <= hei[v]) {
                hei[u] = hei[v] + 1;
                son[u] = v;
            }
        }
    }
}
void dfs_lcp_2(int u) {
    dfn[u] = ++ dfn_;
    // printf("u=%d, hei=%d, dfn=%d\n", u, hei[u], dfn[u]);
    if (son[u]) dfs_lcp_2(son[u]);
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fath[u] && v != son[u]) {
            dfs_lcp_2(v);
        }
    }
}
void dfs_check(int u, f64 m) {
    f64 *fu = f + dfn[u] - 1, *fv;
    f64 scf = sc[fath[u]], scu = sc[u] = scf + (c[u] = a[u] - b[u] * m);
    if (son[u]) dfs_check(son[u], m);
    if (hei[u] >= M) {
        ans = min(ans, fu[M] - scf);
    }
    fu[1] = scu;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fath[u] && v != son[u]) {
            dfs_check(v, m);
            fv = f + dfn[v] - 1;
            for (int i = hei[v]; i >= 1; i --) {
                if (M - i >= 1 && M - i <= hei[u]) {
                    ans = min(ans, fv[i] + fu[M - i] - scf - scu);
                }
            }
            for (int i = hei[v]; i >= 1; i --) {
                fu[i + 1] = min(fu[i + 1], fv[i]);
            }
        }
    }
}

int main() {
    N = read_int(), M = read_int();
    f64 l = 1e12, r = 0, r_;
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = read_int();
        f64 t = 1.0 * a[i] / b[i];
        l = min(l, t), r = max(r, t);
    }
    if (M <= 1) {
        printf("%.2lf\n", l);
        return 0;
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_lcp_1(1, 0);
    dfs_lcp_2(1);
    for (r_ = r += 1; r - l > 1e-5; ) {
        f64 m = (l + r) * 0.5;
        ans = 1e6;
        for (int i = 1; i <= N; i ++) f[i] = 1e100;
        dfs_check(1, m);
        (ans <= 0 ? r : l) = m;
    }
    printf(r == r_ ? "-1\n" : "%.2lf\n", l);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}