//暴力挪动 + 树状数组 O((∑步数) * 20 * logn)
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

int N, Q;

int E = 2, elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
void add_edge(int x, int y, int z) {
    e[E].y = y;
    e[E].z = z;
    e[E].next = elast[x];
    elast[x] = E ++;
}

int fath[MAX_N], depth[MAX_N], size[MAX_N], dis[MAX_N];
int son[MAX_N], anc[MAX_N], dfn[MAX_N][2], dfn_;
void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    size[u] = 1;
    depth[u] = depth[fa] + 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dis[v] = dis[u] + e[j].z;
            dfs_tcp_1(v, u);
            size[u] += size[v];
            son[u] = size[son[u]] < size[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    dfn[u][0] = ++ dfn_;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfn[u][1] = dfn_;
}
int get_dis(int u, int v) {
    int u0 = u, v0 = v;
    while (anc[u] != anc[v]) {
        if (depth[anc[u]] > depth[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    u = depth[u] < depth[v] ? u : v;
    return dis[u0] + dis[v0] - dis[u] * 2;
}

int s[MAX_N], S;
void bit_modify(int u, int x) {
    S += x;
    for (int j = dfn[u][0]; j <= N; j += j & -j) {
        s[j] += x;
    }
}
int bit_query(int u, int v) {
    int res = 0;
    int son = u == fath[v] ? v : u;
    for (int j = dfn[son][1]; j >= 1; j -= j & -j) {
        res += s[j];
    }
    for (int j = dfn[son][0] - 1; j >= 1; j -= j & -j) {
        res -= s[j];
    }
    return son == v ? res : S - res;
}

int gc = 1;
long long ans = 0;
void modify(int u, int x) {
    bit_modify(u, x);
    ans += 1ll * x * get_dis(u, gc);
    for (int j = 1; j; ) {
        for (j = elast[gc]; j; j = e[j].next) {
            int v = e[j].y;
            int sv = bit_query(gc, v);
            if (sv << 1 > S) {
                gc = v;
                ans = ans + 1ll * (S - sv * 2) * e[j].z;
                break;
            }
        }
    }
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        add_edge(x, y, z);
        add_edge(y, x, z);
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 1; i <= Q; i ++) {
        int u = read_int();
        int x = read_int();
        modify(u, x);
        printf("%lld\n", ans);
    }
    return 0;
}