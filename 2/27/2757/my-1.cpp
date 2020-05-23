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

const int MAX_N = 100000 + 5;

int N, M, W;
int color[MAX_N], elast[MAX_N], vis[MAX_N];
int moth[MAX_N], size[MAX_N], gc;
int fath[MAX_N], depth[MAX_N], son[MAX_N], anc[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
priority_queue<int> pq[MAX_N][2];

void dfs_tcp_1(int u, int fa) {
    size[u] = 1;
    fath[u] = fa;
    depth[u] = depth[fa] + 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_tcp_1(v, u);
            size[u] += size[v];
            son[u] = size[son[u]] < size[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}
int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (depth[anc[u]] > depth[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return depth[u] < depth[v] ? u : v;
}
int get_dis(int u, int v) {
    int x = get_lca(u, v);
    return depth[u] + depth[v] - (depth[x] << 1);
}

void dfs_find_gc(int u, int fa, int n) {
    int ms = 0;
    size[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v] && v != fa) {
            dfs_find_gc(v, u, n);
            size[u] += size[v];
            ms = max(ms, size[v]);
        }
    }
    ms = max(ms, n - size[u]);
    gc = ms << 1 <= n ? u : gc;
}
void build_conq(int u, int mo, int n) {
    gc = 0, dfs_find_gc(u, 0, n);
    vis[u = gc] = 1;
    moth[u] = mo;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!vis[v]) {
            build_conq(v, u, size[v] < size[u] ? size[v] : n - size[u]);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    build_conq(1, 0, N);
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int u = read_int();
        if (op == 0) {
            for (int v = u; v; v = moth[v]) {
                int d = get_dis(u, v);
                pq[v][color[u]].push(-d);
            }
            color[u] ^= 1;
        } else {
            int res = N + 1;
            for (int v = u; v; v = moth[v]) {
                while (pq[v][1].size() && pq[v][0].top() == pq[v][1].top()) {
                    pq[v][0].pop();
                    pq[v][1].pop();
                }
                if (pq[v][0].size()) {
                    int d = get_dis(u, v) - pq[v][0].top();
                    res = res > d ? d : res;
                }
            }
            res = res < N ? res : -1;
            printf("%d\n", res);
        }
    }
    return 0;
}