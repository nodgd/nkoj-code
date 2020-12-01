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

int N, Q;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], siz[MAX_N], dep[MAX_N];
int son[MAX_N], anc[MAX_N], dfn[MAX_N][2], dfn_, id[MAX_N];
int K, p[MAX_N];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    dep[u] = dep[fa] + 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
    // printf("u=%d, fath=%d, siz=%d, dep=%d, son=%d\n", u, fath[u], siz[u], dep[u], son[u]);
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    dfn[u][0] = ++ dfn_;
    id[dfn_] = u;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfn[u][1] = dfn_;
}
inline bool cmp_by_dep(int u, int v) {
    return dep[u] < dep[v];
}
inline bool check_ancestor(int u, int anc_) {
    return dfn[anc_][0] < dfn[u][0] && dfn[u][1] <= dfn[anc_][1];
}
inline int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return dep[u] < dep[v] ? u : v;
}
inline int get_anc_under(int u, int anc_) {
    int v = id[dfn[anc_][0] + 1];
    // fprintf(stderr, "get_anc_under: u=%d, anc_=%d, v=%d\n", u, anc_, v);
    if (u == v || check_ancestor(u, v)) return v;
    for (; fath[anc[u]] != anc_; u = fath[anc[u]]);
    return anc[u];
}

void solve_one() {
    K = read_int();
    for (int i = 1; i <= K; i ++) {
        p[i] = read_int();
    }
    // fprintf(stderr, "solve_one: K=%d\n", K);
    sort(p + 1, p + 1 + K, cmp_by_dep);
    if (p[K] == 1) {
        printf("YES 1 1\n");
        return;
    }
    int x = fath[p[K]], y = fath[p[K]], z = fath[p[K]];
    for (int i = K - 1; i >= 1; i --) {
        // fprintf(stderr, "    0\n");
        int u = p[i] == x ? x : check_ancestor(x, p[i]) ? get_anc_under(x, p[i]) : fath[p[i]];
        // fprintf(stderr, "    i=%d,p=%d,u=%d, x=%d,y=%d,z=%d\n", i, p[i], u, x, y, z);
        if (u == z || u == y || u == x || check_ancestor(u, z) && 
            (check_ancestor(y, u) || check_ancestor(x, u))) {
            // fprintf(stderr, "        1\n");
            ;
        } else if (y == z) {
            // fprintf(stderr, "        2\n");
            if (!check_ancestor(u, z)) {
                y = u, z = get_lca(z, u);
            } else if (check_ancestor(x, get_anc_under(u, z))) {
                printf("NO\n");
                return;
            } else {
                y = u;
            }
        } else {
            // fprintf(stderr, "        3\n");
             if (check_ancestor(u, y)) {
                y = u;
            } else {
                printf("NO\n");
                return;
            }
        }
    }
    printf("YES %d %d\n", x, y);
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    // for (int i = 1; i <= N; i ++) {
    //     fprintf(stderr, "i=%d, fath=%d, dep=%d\n", i, fath[i], dep[i]);
    // }
    for (; Q --; solve_one());
    return 0;
}