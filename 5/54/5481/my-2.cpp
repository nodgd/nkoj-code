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
const int MAX_N = 1000000 + 5;

int N, a[MAX_N];
int E, ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
vector<pair<int,int>> e;
int fath[MAX_N], vis[MAX_N], n, p[MAX_N];
i64 f[MAX_N][2], g[MAX_N][2], ans, ans_sum;

int get_fath(int u) {
    return fath[u] == u ? u : fath[u] = get_fath(fath[u]);
}
void add_edge(int x, int y) {
    ey[E] = y, enext[E] = elast[x], elast[x] = E ++;
    ey[E] = x, enext[E] = elast[y], elast[y] = E ++;
}
void dfs_init(int u, int fa) {
    fath[u] = fa;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_init(v, u);
        }
    }
}
void dp(int u, int fa) {
    f[u][1] = a[u];
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa && !vis[v]) {
            dp(v, u);
            f[u][0] += max(f[v][0], f[v][1]);
            f[u][1] += f[v][0];
        }
    }
}

int main() {
    N = read_int(), E = 2;
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1, j; i <= N; i ++) {
        a[i] = read_int(), j = read_int();
        if (get_fath(i) != get_fath(j)) {
            add_edge(i, j);
            fath[i] = j;
        } else {
            e.push_back(make_pair(i, j));
        }
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = 0;
    }
    for (auto ei: e) {
        int s = ei.first, t = ei.second;
        dfs_init(s, 0);
        n = 0;
        for (int u = t; u; u = fath[u]) {
            vis[p[++ n] = u] = 2;
        }
        for (int i = 1; i <= n; i ++) {
            dp(p[i], 0);
        }
        g[1][0] = g[1][1] = 0;
        for (int i = 2; i <= n; i ++) {
            g[i][0] = f[p[i]][0] + max(g[i - 1][0], g[i - 1][1]);
            g[i][1] = f[p[i]][1] + g[i - 1][0];
        }
        ans = max(g[n][0], g[n][1]) + f[p[1]][0];
        g[0][0] = g[0][1] = 0;
        for (int i = 1; i < n; i ++) {
            g[i][0] = f[p[i]][0] + max(g[i - 1][0], g[i - 1][1]);
            g[i][1] = f[p[i]][1] + g[i - 1][0];
        }
        ans = max(ans, max(g[n - 1][0], g[n - 1][1]) + f[p[n]][0]);
        ans_sum += ans;
        printf("ans=%lld\n", ans_sum);
    }
    printf("%lld\n", ans_sum);
    return 0;
}