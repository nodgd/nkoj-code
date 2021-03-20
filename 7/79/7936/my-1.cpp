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

const int MAX_N = 500000 + 5;
const int MAX_Z = 1 << 22 | 5;
const int INF32 = 1e9;

int N, Z;
int trs[MAX_N], trb[MAX_N];
int dep[MAX_N], siz[MAX_N], son[MAX_N];
int dfn[MAX_N], dfn_, id[MAX_N];
int a[MAX_N], ans[MAX_N], md[MAX_Z];

void dfs_init(int u) {
    siz[u] = 1, id[dfn[u] = ++ dfn_] = u;
    for (int v = trs[u]; v; v = trb[v]) {
        dfs_init(v);
        siz[u] += siz[v];
        son[u] = siz[son[u]] < siz[v] ? v : son[u];
    }
}
inline void one_query(int &res, int av, int dv) {
    res = max(res, md[av] + dv);
    for (int j = 1; j < Z; j <<= 1) {
        res = max(res, md[av ^ j] + dv);
    }
}
inline void one_insert(int v) {
    md[a[v]] = max(md[a[v]], dep[v]);
}
inline void subtree_reset(int v) {
    int l = dfn[v], r = l + siz[v] - 1;
    for (int i = l; i <= r; i ++) {
        md[a[id[i]]] = -INF32;
    }
}
void dfs_dsu(int u, int keep) {
    for (int v = trs[u]; v; v = trb[v]) {
        if (v != son[u]) dfs_dsu(v, 0);
    }
    if (son[u]) dfs_dsu(son[u], 1);
    for (int v = trs[u]; v; v = trb[v]) {
        if (v != son[u]) {
            int l = dfn[v], r = l + siz[v] - 1;
            for (int i = l; i <= r; i ++) one_query(ans[u], a[id[i]], dep[id[i]]);
            for (int i = l; i <= r; i ++) one_insert(id[i]);
        }
    }
    one_insert(u), one_query(ans[u], a[u], dep[u]);
    ans[u] -= dep[u] << 1;
    for (int v = trs[u]; v; v = trb[v]) {
        ans[u] = max(ans[u], ans[v]);
    }
    if (!keep) subtree_reset(u);
}

int main() {
    N = read_int();
    for (int i = 2; i <= N; i ++) {
        int fa = read_int();
        char ch = read_char();
        for (; ch < 'a'; ch = read_char());
        Z = max(Z, (int) (ch - 'a'));
        trb[i] = trs[fa], trs[fa] = i;
        dep[i] = dep[fa] + 1;
        a[i] = a[fa] ^ 1 << ch - 'a';
    }
    Z = 1 << Z + 1;
    for (int i = 0; i < Z; i ++) md[i] = -INF32;
    dfs_init(1), dfs_dsu(1, 1);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", ans[i], i < N ? ' ' : '\n');
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}