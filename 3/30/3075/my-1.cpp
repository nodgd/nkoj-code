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
int a[MAX_N], sa[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], depth[MAX_N], size[MAX_N], son[MAX_N], anc[MAX_N], dfi[MAX_N][2], dfi_;
int m, p[MAX_N], n, q[MAX_N], ans;

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    depth[u] = depth[fa] + 1;
    size[u] = 1;
    sa[u] = sa[fa] + a[u];
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs_tcp_1(v, u);
            size[u] += size[v];
            son[u] = size[son[u]] < size[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    dfi[u][0] = ++ dfi_;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfi[u][1] = dfi_;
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
bool cmp_by_dfi(int u, int v) {
    return dfi[u][0] < dfi[v][0];
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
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
    while (Q --) {
        int m = read_int();
        for (int i = 1; i <= m; i ++) {
            p[i] = read_int();
        }
        sort(p + 1, p + 1 + m, cmp_by_dfi);
        q[n = 1] = p[1];
        ans = 0;
        for (int i = 2; i <= m; i ++) {
            if (dfi[q[n]][1] < dfi[p[i]][1]) {
                int u = get_lca(q[n], p[i]);
                ans += sa[q[n]] - sa[u];
                for (; n && dfi[q[n]][0] >= dfi[u][0]; n --);
                if (!n || u != q[n]) {
                    q[++ n] = u;
                }
            }
            q[++ n] = p[i];
        }
        ans += sa[q[n]] - sa[fath[q[1]]];
        printf("%d\n", ans);
    }
    return 0;
}