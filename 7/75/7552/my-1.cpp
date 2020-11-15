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
const int MAX_M = 100000 + 5;

int N, M, a[MAX_N];
int E, ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int dfn[MAX_N][2], dfn_, da[MAX_N << 1];
int fl[MAX_N << 1], cnt[MAX_M];
int f[MAX_N][2], ans;

inline void add_edge(int x, int y) {
    ey[++ E] = y;
    enext[E] = elast[x];
    elast[x] = E;
    ey[++ E] = x;
    enext[E] = elast[y];
    elast[y] = E;
}
void dp1(int u, int fa) {
    dfn[u][0] = ++ dfn_;
    da[dfn_] = a[u];
    f[u][0] = 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dp1(v, u);
            f[u][0] = max(f[u][0], f[v][0] + 1);
        }
    }
    dfn[u][1] = dfn_;
}
void dp2(int u, int fa) {
    int t0 = f[u][1], t1 = 0;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            int t = f[v][0] + 1;
            if (t0 < t) {
                t1 = t0, t0 = t;
            } else if (t1 < t) {
                t1 = t;
            }
        }
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            f[v][1] = (f[v][0] + 1 == t0 ? t1 : t0) + 1;
            dp2(v, u);
        }
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        add_edge(x, y);
    }
    dp1(1, 0);
    f[1][1] = 1;
    dp2(1, 0);
    for (int i = 1; i <= N; i ++) {
        da[i + N] = da[i];
    }
    for (int i = 1, j = 1, m = 0; i <= N + N; i ++) {
        m += cnt[da[i]] ++ == 0;
        for (; j < i && cnt[da[j]] > 1; j ++) {
            cnt[da[j]] --;
        }
        fl[i] = m == M ? j : 0;
    }
    for (int i = 1; i <= N; i ++) {
        if (dfn[i][0] <= fl[dfn[i][1]]) {
            ans = max(ans, f[i][1]);
        }
        if (dfn[i][1] + 1 <= fl[dfn[i][0] - 1 + N]) {
            ans = max(ans, f[i][0] + 1);
        }
    }
    printf("%d\n", ans);
    return 0;
}