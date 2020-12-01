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

const int MAX_N = 200000 + 5;
const int MAX_M = 400000 + 5;

int N, M;
int E, ey[MAX_M], enext[MAX_M], elast[MAX_N];
int dfn[MAX_N], low[MAX_N], dfn_;
int s[MAX_N], s_top;
int DCC, trs[MAX_N], trb[MAX_N];
int c[MAX_N], siz[MAX_N];
long long ans;

inline void add_edge(int x, int y) {
    ey[++ E] = y;
    enext[E] = elast[x];
    elast[x] = E;
    ey[++ E] = x;
    enext[E] = elast[y];
    elast[y] = E;
}

void dfs_tarjan(int u, int fa) {
    dfn[u] = low[u] = ++ dfn_;
    s[++ s_top] = u;
    c[u] = -1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!dfn[v]) {
            dfs_tarjan(v, u);
            low[u] = min(low[u], low[v]);
        } else if (v != fa) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (fa && low[u] >= dfn[fa]) {
        int p = N + ++ DCC;
        trb[p] = trs[fa];
        trs[fa] = p;
        c[p] = 1;
        for (int v = 0; v != u; ) {
            v = s[s_top --];
            trb[v] = trs[p];
            trs[p] = v;
            c[p] ++;
        }
    }
}

void dp(int u, int n) {
    siz[u] = u <= N;
    for (int v = trs[u]; v; v = trb[v]) {
        dp(v, n);
        ans += 1ll * c[u] * siz[v] * siz[u];
        siz[u] += siz[v];
    }
    ans += 1ll * c[u] * siz[u] * (n - siz[u]);
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        add_edge(x, y);
    }
    for (int i = 1; i <= N; i ++) {
        if (!dfn[i]) {
            int t = dfn_;
            dfs_tarjan(i, 0);
            dp(i, dfn_ - t);
        }
    }
    printf("%lld\n", ans << 1);
    return 0;
}