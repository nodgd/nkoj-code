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

const int MAX_N = 100000 + 5;
const i64 INF64 = 1e18;

int N;
i64 ans[MAX_N];
namespace Tree1 {
    int elast[MAX_N], ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1];
    int gc, siz[MAX_N], moth[MAX_N], lev[MAX_N];
    vector<int> ver[MAX_N];
    i64 dis[MAX_N];
    
}
namespace Tree2 {
    int elast[MAX_N], ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1];
    int ver[20][MAX_N << 1], lg2[MAX_N << 1];
    int dfn[MAX_N][2], *id = ver[0], dfn_, dep[MAX_N];
    int s[MAX_N], s_top, vis[MAX_N];
    vector<int> son[MAX_N];
    i64 dis[MAX_N], *w = Tree1::dis, f1[MAX_N], f2[MAX_N];
}

namespace Tree1 {
    void read() {
        for (int i = 1, j = 2; i < N; i ++) {
            int x = read_int(), y = read_int(), z = read_int();
            ey[j] = y, ez[j] = z, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, ez[j] = z, enext[j] = elast[y], elast[y] = j ++;
        }
    }
    void dfs_center(int u, int fa, int n) {
        int ms = 0;
        siz[u] = 1;
        for (int j = elast[u], v; j; j = enext[j]) {
            if ((v = ey[j]) != fa && lev[v] == -1) {
                dfs_center(v, u, n);
                siz[u] += siz[v];
                ms = max(ms, siz[v]);
            }
        }
        ms = max(ms, n - siz[u]);
        if (ms << 1 <= n) gc = u;
    }
    void conq_build(int u, int n, int mo) {
        gc = 0;
        dfs_center(u, 0, n);
        u = gc;
        moth[u] = mo;
        lev[u] = mo ? lev[mo] + 1 : 0;
        for (int j = elast[u], v; j; j = enext[j]) {
            if (lev[v = ey[j]] == -1) {
                int s = siz[v] < siz[u] ? siz[v] : n - siz[u];
                conq_build(v, s, u);
            }
        }
        siz[u] = n;
    }
    void init_conq() {
        for (int i = 1; i <= N; i ++) {
            lev[i] = -1;
        }
        conq_build(1, N, 0);
        for (int i = 1; i <= Tree2::dfn_; i ++) {
            int x = Tree2::id[i];
            if (Tree2::dfn[x][0] != i) continue;
            for (int y = x; y; y = moth[y]) {
                ver[y].push_back(x);
            }
        }
    }
    void dfs_collect(int u, int fa, i64 d, int lev_) {
        dis[u] = d;
        for (int j = elast[u], v; j; j = enext[j]) {
            if ((v = ey[j]) != fa && lev[v] >= lev_) {
                dfs_collect(v, u, d + ez[j], lev_);
            }
        }
    }
}
namespace Tree2 {
    void read() {
        for (int i = 1, j = 2; i < N; i ++) {
            int x = read_int(), y = read_int(), z = read_int();
            ey[j] = y, ez[j] = z, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, ez[j] = z, enext[j] = elast[y], elast[y] = j ++;
        }
    }
    void dfs(int u, int fa) {
        id[++ dfn_] = u;
        dfn[u][0] = dfn_;
        dep[u] = dep[fa] + 1;
        for (int j = elast[u], v; j; j = enext[j]) {
            if ((v = ey[j]) != fa) {
                dis[v] = dis[u] + ez[j];
                dfs(v, u);
                id[++ dfn_] = u;
            }
        }
        dfn[u][1] = dfn_;
    }
    void init_lca() {
        dfs(1, 0);
        for (int i = 2; i <= dfn_; i ++) {
            lg2[i] = lg2[i >> 1] + 1;
        }
        for (int j = 1; 1 << j <= dfn_; j ++) {
            for (int i = dfn_ - (1 << j) + 1; i >= 1; i --) {
                int x = ver[j - 1][i], y = ver[j - 1][i + (1 << j - 1)];
                ver[j][i] = dep[x] <= dep[y] ? x : y;
            }
        }
    }
    int get_lca(int x, int y) {
        if (dfn[x][0] > dfn[y][0]) swap(x, y);
        if (dfn[x][1] > dfn[y][0]) return x;
        int l = dfn[x][1], r = dfn[y][0], j = lg2[r - l + 1];
        x = ver[j][l], y = ver[j][r - (1 << j) + 1];
        return dep[x] <= dep[y] ? x : y;
    }
    void dp1(int u) {
        f1[u] = f2[u] = INF64;
        for (int v: son[u]) {
            dp1(v);
            f1[u] = min(f1[u], f1[v] + dis[v] - dis[u]);
        }
        if (vis[u]) {
            ans[u] = min(ans[u], f1[u] + w[u]);
            f1[u] = min(f1[u], w[u]);
        }
    }
    void dp2(int u) {
        if (vis[u]) {
            ans[u] = min(ans[u], f2[u] + w[u]);
            f2[u] = min(f2[u], w[u]);
        }
        i64 t1 = f2[u], t2 = INF64, t;
        for (int v: son[u]) {
            t = f1[v] + dis[v] - dis[u];
            if (t1 > t) t2 = t1, t1 = t;
            else if (t2 > t) t2 = t;
        }
        for (int v: son[u]) {
            t = f1[v] + dis[v] - dis[u];
            f2[v] = (t1 != t ? t1 : t2) + dis[v] - dis[u];
            dp2(v);
        }
        son[u].clear();
        vis[u] = 0;
    }
    void solve(const vector<int> &p) {
        for (int v: p) vis[v] = 1;
        if (p.size() < N) {
            int n = p.size(), x, y;
            s[s_top = 1] = p[0];
            for (int i = 1; i < n; i ++) {
                x = get_lca(s[s_top], p[i]);
                for (y = 0; s_top && dfn[s[s_top]][0] > dfn[x][0]; y = s[s_top --]) {
                    if (y) son[s[s_top]].push_back(y);
                }
                if (y) son[x].push_back(y);
                if (!s_top || s[s_top] != x) s[++ s_top] = x;
                s[++ s_top] = p[i];
            }
            for (y = 0; s_top; y = s[s_top --]) {
                if (y) son[s[s_top]].push_back(y);
            }
            dp1(y), dp2(y);
        } else {
            for (int i = 1; i < N; i ++) {
                int x = ey[i << 1 | 1], y = ey[i << 1];
                if (dis[x] > dis[y]) swap(x, y);
                son[x].push_back(y);
            }
            dp1(1), dp2(1);
        }
    }
}

int main() {
    N = read_int();
    Tree1::read();
    Tree2::read();
    Tree2::init_lca();
    Tree1::init_conq();
    for (int i = 1; i <= N; i ++) {
        ans[i] = INF64;
    }
    for (int i = 1; i <= N; i ++) {
        if (Tree1::siz[i] == 1) continue;
        Tree1::dfs_collect(i, 0, 0, Tree1::lev[i]);
        Tree2::solve(Tree1::ver[i]);
    }
    for (int i = 1; i <= N; i ++) {
        write_int(ans[i]), write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}