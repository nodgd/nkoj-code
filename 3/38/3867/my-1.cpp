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
const int MAX_N = 100000 + 5;

int N;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], hei[MAX_N], dep[MAX_N], son[MAX_N], dfn[MAX_N], dfn_;
i64 f[MAX_N], g[MAX_N << 1], ans;

void dfs_init(int u, int fa) {
    fath[u] = fa, hei[u] = 0, dep[u] = dep[fa] + 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_init(v, u);
            if (hei[u] <= hei[v]) {
                son[u] = v;
                hei[u] = hei[v] + 1;
            }
        }
    }
}
void dfs_solve(int u, int anc) {
    dfn[u] = ++ dfn_;
    if (son[u]) dfs_solve(son[u], anc);
    i64 *fu = f + dfn[u], *gu = g + dfn[anc] * 2 + hei[u];
    ans += gu[0], fu[0] ++;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fath[u] && v != son[u]) {
            dfs_solve(v, v);
            i64* fv = f + dfn[v], *gv = g + dfn[v] * 2 + hei[v];
            for (int d = 0; d <= hei[v]; d ++) {
                ans += fv[d] * gu[d + 1];
                if (d) ans += gv[d] * fu[d - 1];
            }
            for (int d = 0; d <= hei[v]; d ++) {
                if (d) gu[d - 1] += gv[d];
                gu[d + 1] += fv[d] * fu[d + 1];
                fu[d + 1] += fv[d];
            }
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1, j = 2; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_init(1, 0);
    dfs_solve(1, 1);
    printf("%lld\n", ans);
    return 0;
}