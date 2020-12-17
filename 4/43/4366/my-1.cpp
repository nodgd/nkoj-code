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

const int MAX_N = 100000 + 5;

int N, M, Q, Bs;
int bv[MAX_N], bw[MAX_N], col[MAX_N];
int elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
int fath[MAX_N], siz[MAX_N], depth[MAX_N];
int son[MAX_N], anc[MAX_N], dfn[MAX_N][2], dfn_;
int id[MAX_N << 1];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    depth[u] = depth[fa] + 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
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
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
    dfn[u][1] = ++ dfn_;
    id[dfn_] = u;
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

int Qm, Qq, qqi[MAX_N];
struct Modify {
    int u, c;
} qm[MAX_N];
struct Query {
    int l, r, t, lca, bl, br;
    i64 ans;
    void init(int u, int v) {
        if (dfn[u][0] > dfn[v][0]) {
            swap(u, v);
        }
        if (dfn[u][1] < dfn[v][0]) {
            l = dfn[u][1];
            lca = get_lca(u, v);
        } else {
            l = dfn[u][0];
            lca = 0;
        }
        r = dfn[v][0];
        t = Qm;
    }
} qq[MAX_N];
bool cmp_by_lrt(int i, int j) {
    if (qq[i].bl != qq[j].bl) {
        return qq[i].bl < qq[j].bl;
    } else if (qq[i].br != qq[j].br) {
        return qq[i].bl & 1 ^ qq[i].br < qq[j].br;
    } else {
        return qq[i].br & 1 ^ qq[i].t < qq[j].t;
    }
}
bool cmp_by_lr(int i, int j) {
    if (qq[i].bl != qq[j].bl) {
        return qq[i].bl < qq[j].bl;
    } else {
        return qq[i].bl & 1 ^ qq[i].r < qq[j].r;
    }
}

struct DataStructure {
    i64 ans;
    int l, r, t, cnt[MAX_N], vis[MAX_N];
    void init() {
        l = 1, r = 0, t = 0, ans = 0;
        memset(cnt, 0, sizeof(int) * (M + 1));
        memset(vis, 0, sizeof(int) * (N + 1));
    }
    inline void push_pop(int u) {
        if (vis[u] ^= 1) {
            ans += 1ll * bw[++ cnt[col[u]]] * bv[col[u]];
        } else {
            ans -= 1ll * bw[cnt[col[u]] --] * bv[col[u]];
        }
    }
    inline void apply_modify(int u, int &c1) {
        int &c0 = col[u];
        if (vis[u]) {
            ans -= 1ll * bw[cnt[c0] --] * bv[c0];
            ans += 1ll * bw[++ cnt[c1]] * bv[c1];
        }
        swap(c0, c1);
    }
    void move(int ql, int qr, int qt) {
        for (; r < qr; push_pop(id[++ r]));
        for (; l > ql; push_pop(id[-- l]));
        for (; r > qr; push_pop(id[r --]));
        for (; l < ql; push_pop(id[l ++]));
        for (; t < qt; t ++, apply_modify(qm[t].u, qm[t].c));
        for (; t > qt; apply_modify(qm[t].u, qm[t].c), t --);
    }
} ds;

int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    for (int i = 1; i <= M; i ++) {
        bv[i] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        bw[i] = read_int();
    }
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
    for (int i = 1; i <= N; i ++) {
        col[i] = read_int();
    }
    for (int i = 1; i <= Q; i ++) {
        int ty = read_int();
        int u = read_int();
        int v = read_int();
        if (ty == 0) {
            qm[++ Qm] = (Modify) {u, v};
        } else {
            qq[++ Qq].init(u, v);
        }
    }
    Bs = Qm ? 2000 : 400;
    for (int i = 1; i <= Qq; i ++) {
        qqi[i] = i;
        qq[i].bl = (qq[i].l - 1) / Bs;
        qq[i].br = (qq[i].r - 1) / Bs;
    }
    sort(qqi + 1, qqi + 1 + Qq, Qm ? cmp_by_lrt : cmp_by_lr);
    ds.init();
    for (int ii = 1; ii <= Qq; ii ++) {
        int i = qqi[ii];
        ds.move(qq[i].l, qq[i].r, qq[i].t);
        if (qq[i].lca) ds.push_pop(qq[i].lca);
        qq[i].ans = ds.ans;
        if (qq[i].lca) ds.push_pop(qq[i].lca);
    }
    for (int i = 1; i <= Qq; i ++) {
        printf("%lld\n", qq[i].ans);
    }
    return 0;
}