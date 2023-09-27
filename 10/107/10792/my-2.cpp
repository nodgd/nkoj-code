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
const int V_MAX = 200000;

int T, N;
int ax[MAX_N], av[MAX_N];
vector<int> divisor[MAX_N], dver[MAX_N], dall;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int lg2[MAX_N], dep[MAX_N], dfn[MAX_N][2], dfn_, ver[20][MAX_N << 1];
int s[MAX_N], s_top, trs[MAX_N], trb[MAX_N], vis[MAX_N];
i64 f[MAX_N];
i64 ans, ans_d;

void init_divisor() {
    for (int i = 2; i <= V_MAX; i ++) {
        for (int j = i; j <= V_MAX; j += i) {
            divisor[j].push_back(i);
        }
    }
}
void dfs_init(int u, int fa) {
    ver[0][++ dfn_] = u;
    dfn[u][0] = dfn_;
    dep[u] = dep[fa] + 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_init(v, u);
            ver[0][++ dfn_] = u;
        }
    }
    dfn[u][1] = dfn_;
}
void init_lca() {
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

int vtree_build(const vector<int> &p) {
    auto add_edge = [] (int x, int y) {
        trb[y] = trs[x], trs[x] = y;
    };
    s_top = 0;
    int y, z;
    for (int x: p) {
        vis[x] = 1;
        for (y = 0; s_top && dfn[s[s_top]][1] < dfn[x][0]; y = s[s_top --]) {
            if (y) add_edge(s[s_top], y);
        }
        if (y) {
            z = get_lca(y, x);
            add_edge(z, y);
            if (!s_top || z != s[s_top]) {
                s[++ s_top] = z;
            }
        }
        s[++ s_top] = x;
    }
    for (y = 0; s_top; y = s[s_top --]) {
        if (y) add_edge(s[s_top], y);
    }
    return y;
}
void vtree_dp(int u) {
    f[u] = 0;
    for (int v = trs[u]; v; v = trb[v]) {
        vtree_dp(v);
        f[u] += f[v];
    }
    if (vis[u] && f[u] < av[u]) {
        f[u] = av[u];
    }
}
void vtree_dfs(int u, vector<int> &p) {
    if (vis[u] && f[u] == av[u]) {
        return p.push_back(u);
    }
    for (int v = trs[u]; v; v = trb[v]) {
        vtree_dfs(v, p);
    }
}
void vtree_clear(int u) {
    for (int v = trs[u]; v; v = trb[v]) {
        vtree_clear(v);
    }
    vis[u] = 0, trs[u] = 0;
}

int main() {
    init_divisor();
    for (T = read_int(); T --; ) {
        N = read_int();
        for (int i = 1, j = 1; i < N; i ++) {
            int x = read_int(), y = read_int();
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
        for (int i = 1; i <= N; i ++) {
            ax[i] = read_int(), av[i] = read_int();
        }
        dfs_init(1, 0);
        init_lca();
        for (int i = 1; i <= dfn_; i ++) {
            int x = ver[0][i];
            if (i != dfn[x][0]) continue;
            for (int d: divisor[ax[x]]) {
                dver[d].push_back(x);
                dall.push_back(d);
            }
        }

        if (dall.size() > V_MAX) {
            dall.clear();
            for (int i = 2; i <= V_MAX; i ++) {
                dall.push_back(i);
            }
        } else {
            sort(dall.begin(), dall.end());
            int n = unique(dall.begin(), dall.end()) - dall.begin();
            dall.resize(n);
        }
        for (int d: dall) {
            if (dver[d].empty()) continue;
            int rt = vtree_build(dver[d]);
            vtree_dp(rt);
            if (ans < f[rt] * d) {
                ans = f[rt] * d;
                ans_d = d;
            }
            vtree_clear(rt);
        }
        if (1) {
            int rt = vtree_build(dver[ans_d]);
            vtree_dp(rt);
            vector<int> p;
            vtree_dfs(rt, p);
            vtree_clear(rt);
            printf("%lld %lld\n", ans, ans_d);
            int n = p.size();
            printf("%d\n", n);
            for (int i = 0; i < n; i ++) {
                printf("%d%c", p[i], i + 1 < n ? ' ' : '\n');
            }
        }

        ans = 0, dfn_ = 0;
        for (int i = 1; i <= N; i ++) elast[i] = 0;
        for (int d: dall) dver[d].clear();
        dall.clear();
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}