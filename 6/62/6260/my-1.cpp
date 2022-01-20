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
typedef double f64;
const int MAX_N = 100000 + 5;

int N, M, A;
int va[MAX_N], vt[MAX_N];
int trs[MAX_N], trb[MAX_N];
int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N];
int anc[MAX_N], dfn[MAX_N][2], dfn_, id[MAX_N];
f64 qans[MAX_N];

void add_vertex(int x, int y, int fa, int t) {
    va[x] = y;
    A = max(A, y);
    vt[x] = t;
    trb[x] = trs[fa];
    trs[fa] = x;
}
void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1;
    for (int v = trs[u]; v; v = trb[v]) {
        dfs_tcp_1(v, u);
        siz[u] += siz[v];
        son[u] = siz[son[u]] < siz[v] ? v : son[u];
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_, id[dfn[u][0] = ++ dfn_] = u;
    if (son[u]) dfs_tcp_2(son[u], anc_);
    for (int v = trs[u]; v; v = trb[v]) {
        if (v != son[u]) dfs_tcp_2(v, v);
    }
    dfn[u][1] = dfn_;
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

namespace Task2 {
    const int H = 100;
    int Q, B, bel[MAX_N], hei[MAX_N];
    struct Query {
        int u, v, t, bid, vid, lca;
        void normalize() {
            if (dfn[u][0] > dfn[v][0]) swap(u, v);
            bid = bel[u];
            vid = dfn[v][0];
            lca = get_lca(u, v);
        }
        bool operator < (const Query &t) const {
            if (bid != t.bid) return bid < t.bid;
            if (bid & 1) return vid < t.vid;
            return vid > t.vid;
        }
    } q[MAX_N];

    void add_query(int u, int v, int t) {
        q[++ Q] = (Query) {u, v, t};
    }
    void dfs_block_1(int u) {
        hei[u] = 1;
        for (int v = trs[u]; v; v = trb[v]) {
            dfs_block_1(v);
            if (hei[v] < H) {
                hei[u] = max(hei[u], hei[v] + 1);
            }
        }
    }
    void dfs_block_2(int u) {
        bel[u] = u == 1 || hei[u] == H ? ++ B : bel[fath[u]];
        for (int v = trs[u]; v; v = trb[v]) {
            dfs_block_2(v);
        }
    }

    namespace Data {
        int u, v, vis[MAX_N], cnt[MAX_N];
        i64 s0, s1, s2;
        void init() {
            u = v = 1;
        }
        inline void push(i64 x) {
            if (++ cnt[x] == 1) s0 ++, s1 += x, s2 += x * x;
        }
        inline void pop(i64 x) {
            if (-- cnt[x] == 0) s0 --, s1 -= x, s2 -= x * x;
        }
        inline void modify(int u) {
            (vis[u] ^= 1) ? push(va[u]) : pop(va[u]);
        }
        void move_to(int u_, int v_) {
            static int n, p[MAX_N];
            int y = get_lca(u, u_);
            for (int x = u; x != y; x = fath[x]) modify(x);
            for (int x = u_; x != y; x = fath[x]) modify(x);
            y = get_lca(v, v_);
            for (int x = v; x != y; x = fath[x]) modify(x);
            for (int x = v_; x != y; x = fath[x]) modify(x);
            u = u_, v = v_;
        }
        f64 query() {
            int y = get_lca(u, v);
            modify(y);
            f64 t = 1.0 / s0;
            t = (s2 - t * s1 * s1) * t;
            modify(y);
            return t;
        }
    }

    void main() {
        dfs_block_1(1);
        dfs_block_2(1);
        for (int i = 1; i <= Q; i ++) {
            q[i].normalize();
        }
        sort(q + 1, q + 1 + Q);
        Data::init();
        for (int i = 1; i <= Q; i ++) {
            Data::move_to(q[i].u, q[i].v);
            qans[q[i].t] = Data::query();
        }
    }
}
namespace Task3 {
    int Q, qu[MAX_N], qt[MAX_N], qnext[MAX_N], qlast[MAX_N];
    namespace Data {
        set<int> vis[MAX_N];
        i64 s0[MAX_N], s1[MAX_N], s2[MAX_N];
        
        

    }
    void add_query(int u, int t) {
        Q ++, qu[Q] = u, qt[Q] = t;
        qnext[Q] = qlast[u], qlast[u] = Q;
    }
    void dfs_solve(int u, int kp) {
        

    }
    void main() {
        dfs_solve(1, 1);

    }
}


int main() {
    M = read_int();
    A = va[N = 1] = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        if (op == 1) {
            int x = read_int(), y = read_int(), fa = read_int();
            N = max(N, x);
            add_vertex(x, y, fa, i);
        } else if (op == 2) {
            int x = read_int(), y = read_int();
            Task2::add_query(x, y, i);
        } else if (op == 3) {
            int x = read_int();
            Task3::add_query(x, i);
        }
        qans[i] = -1;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 1; i <= N; i ++) {
        printf("i=%d, va=%d, fath=%d, dep=%d, son=%d, dfn=%d,%d\n", i, va[i], fath[i], dep[i], son[i], dfn[i][0], dfn[i][1]);
    }
    Task2::main();
    Task3::main();
    for (int i = 1; i <= M; i ++) {
        if (qans[i] != -1) printf("%.7lf\n", qans[i]);
    }
    return 0;
}