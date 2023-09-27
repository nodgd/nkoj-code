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

int T, N, A;
int a[MAX_N], b[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int dfn[MAX_N][2], dfn_, dep[MAX_N];
int lg2[MAX_N << 1], st[20][MAX_N << 1], *id = st[0];
vector<int> d[MAX_N], ver[MAX_N];
vector<int> son[MAX_N], val, stk, v_;
i64 ans, ans_g, f[MAX_N];

void init_divisor(int M) {
    for (int i = 1; i <= M; i ++) {
        for (int j = i; j <= M; j += i) {
            d[j].push_back(i);
        }
    }
}
void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    dfn[u][0] = dfn[u][1] = ++ dfn_, id[dfn_] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs(v, u);
            dfn[u][1] = ++ dfn_, id[dfn_] = u;
        }
    }
}
void init_lca() {
    dfs(1, 0);
    for (int i = 2; i <= dfn_; i ++) lg2[i] = lg2[i >> 1] + 1;
    for (int j = 1; 1 << j <= dfn_; j ++) {
        for (int i = dfn_ - (1 << j) + 1; i >= 1; i --) {
            int x = st[j - 1][i], y = st[j - 1][i + (1 << j - 1)];
            st[j][i] = dep[x] <= dep[y] ? x : y;
        }
    }
}
int get_lca(int x, int y) {
    if (dfn[x][0] > dfn[y][0]) swap(x, y);
    if (dfn[x][1] > dfn[y][0]) return x;
    int l = dfn[x][1], r = dfn[y][0], j = lg2[r - l + 1];
    x = st[j][l], y = st[j][r - (1 << j) + 1];
    return dep[x] <= dep[y] ? x : y;
}
void dp(int u) {
    f[u] = 0, v_.push_back(u);
    for (int v: son[u]) dp(v), f[u] += f[v];
    if (a[u]) f[u] = max(f[u], (i64)b[u]);
    a[u] = 0;
}
void dp_collect(int u) {
    for (int v: son[u]) f[u] -= f[v];
    if (f[u]) return stk.push_back(u);
    for (int v: son[u]) dp_collect(v);
}
void solve(int g, int ty) {
    int y = 0;
    for (int x: ver[g]) {
        a[x] = 1;
        for (y = 0; stk.size() && dfn[stk.back()][1] < dfn[x][0]; stk.pop_back()) {
            if (y) son[stk.back()].push_back(y);
            y = stk.back();
        }
        if (y) {
            assert(x);
            int z = get_lca(y, x);
            if (stk.empty() || stk.back() != z) {
                assert(son[z].empty());
                stk.push_back(z);
            }
            son[z].push_back(y);
        }
        stk.push_back(x);
    }
    for (y = 0; stk.size(); stk.pop_back()) {
        if (y) son[stk.back()].push_back(y);
        y = stk.back();
    }
    dp(y);
    if (ans < g * f[y]) ans = g * f[y], ans_g = g;
    if (ty) dp_collect(y);
    for (int x: v_) son[x].clear();
    v_.clear();
}

int main() {
    init_divisor(200000);
    for (T = read_int(); T --; ) {
        N = read_int();
        for (int i = 1, j = 1; i < N; i ++) {
            int x = read_int(), y = read_int();
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
        init_lca();
        for (int i = 1; i <= N; i ++) {
            a[i] = read_int(), b[i] = read_int();
        }
        for (int i = 1, x; i <= dfn_; i ++) {
            if (!elast[x = id[i]]) continue;
            for (int t: d[a[x]]) {
                if (ver[t].empty()) val.push_back(t);
                ver[t].push_back(x);
            }
            elast[x] = 0, a[x] = 0;
        }
        sort(val.begin(), val.end());
        for (int g: val) solve(g, 0);
        printf("%lld %lld\n", ans, ans_g);
        solve(ans_g, 1);
        printf("%d\n", (int)stk.size());
        for (int x: stk) printf("%d%c", x, x == stk.back() ? '\n' : ' ');

        for (int x: v_) son[x].clear();
        for (int g: val) ver[g].clear();
        val.clear(), stk.clear();
        dfn_ = 0, ans = 0;
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}