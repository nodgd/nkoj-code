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

const int MAX_N = 100100 + 5;
const int INF32 = 1e9;

int N, M;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int dis[210][MAX_N], fath[MAX_N];
int V, ver[MAX_N];
int siz[MAX_N], dep[MAX_N], son[MAX_N], anc[MAX_N];
int dfn[MAX_N][2], dfn_, id[MAX_N];
int P, p[MAX_N];

void bfs(int st, int d[]) {
    static int q[MAX_N], qhead, qtail;
    for (int i = 1; i <= N; i ++) {
        d[i] = INF32;
    }
    d[st] = 0;
    q[qhead = 0] = st;
    qtail = 1;
    while (qhead != qtail) {
        int u = q[qhead ++];
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (d[v] > d[u] + 1) {
                d[v] = d[u] + 1;
                if (st == 1) {
                    fath[v] = u;
                }
                q[qtail ++] = v;
            }
        }
    }
}
void dfs_tcp_1(int u, int fa) {
    siz[u] = 1;
    dep[u] = dep[fa] + 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (fath[v] == u) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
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
        if (fath[v] == u && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfn[u][1] = dfn_;
}
inline int get_kth_anc(int u, int k) {
    while (dep[u] - dep[anc[u]] < k) {
        k -= dep[u] - dep[anc[u]] + 1;
        u = fath[anc[u]];
    }
    return id[dfn[u][0] - k];
}
inline bool cmp_by_dfn(int u, int v) {
    return dfn[u][0] < dfn[v][0];
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1, j = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    bfs(1, dis[0]);
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 1, j = 1; i <= M; i ++, j += 2) {
        int x = ey[j], y = ey[j + 1];
        if (fath[x] != y && fath[y] != x) {
            ver[++ V] = x;
            ver[++ V] = y;
        }
    }
    sort(ver + 1, ver + 1 + V);
    V = unique(ver + 1, ver + 1 + V) - ver - 1;
    for (int i = 1; i <= V; i ++) {
        bfs(ver[i], dis[i]);
    }
    int ans = 0;
    for (int u = 2; u <= N; u ++) {
        p[P = 1] = get_kth_anc(u, dis[0][u] >> 1);
        for (int i = 1; i <= V; i ++) {
            int v = ver[i], d1 = dis[i][u], d2 = dis[i][1];
            if (d1 <= d2) {
                p[++ P] = get_kth_anc(v, d2 - d1 >> 1);;
            }
        }
        sort(p + 1, p + 1 + P, cmp_by_dfn);
        int res = 0, r = 0;
        for (int i = 1; i <= P; i ++) {
            if (r < dfn[p[i]][0]) {
                res += siz[p[i]];
                r = dfn[p[i]][1];
            }
        }
        ans = max(ans, res);
    }
    printf("%d\n", N - ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}