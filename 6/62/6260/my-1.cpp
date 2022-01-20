#include <bits/stdc++.h>

using namespace std;

const int BnUFFER_SIZE = 1 << 20;
char rb[BnUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BnUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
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

int M, va[MAX_N], vt[MAX_N];
int trs[MAX_N], trb[MAX_N];
int fath[MAX_N], siz[MAX_N], dep[MAX_N], son[MAX_N];
int anc[MAX_N], dfn[MAX_N][2], dfn_, id[MAX_N];
f64 qans[MAX_N];

void add_vertex(int x, int y, int fa, int t) {
    va[x] = y;
    vt[x] = t;
    trb[x] = trs[fa];
    trs[fa] = x;
}
void dfs_tcp_1(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    dep[u] = dep[fa] + 1;
    for (int v = trs[u]; v; v = trb[v]) {
        dfs_tcp_1(v, u);
        siz[u] += siz[v];
        if (siz[son[u]] < siz[v]) {
            son[u] = v;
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
    for (int v = trs[u]; v; v = trb[v]) {
        if (v != son[u]) {
            dfs_tcp_2(v, v);
        }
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
    int Q, Bn, bel[MAX_N], hei[MAX_N];
    struct Query {
        int u, v, t;
        int bid, vid;
        void normalize() {
            if (dfn[u][0] > dfn[v][0]) {
                swap(u, v);
            }
            bid = bel[u];
            vid = dfn[v][0];
        }
        bool operator < (const Query &t) const {
            if (bid != t.bid) {
                return bid < t.bid;
            } else if (bid & 1) {
                return vid < t.vid;
            } else {
                return vid > t.vid;
            }
        }
    } q[MAX_N];

    void add_query(int u, int v, int t) {
        q[++ Q] = (Query) {u, v, t};
    }
    void dfs_block(int u) {
        hei[u] = 1;
        for (int v = trs[u]; v; v = trb[v]) {
            dfs_block(v);
            if (hei[v] < H && hei[u] <= hei[v]) {
                hei[u] = hei[v] + 1;
            }
        }
    }

    int now_u, now_v;
    int vis[MAX_N], cnt[MAX_N];
    i64 s0, s1, s2;

    inline void push(i64 val) {
        if (++ cnt[val] == 1) {
            s0 += 1;
            s1 += val;
            s2 += val * val;
        }
    }
    inline void pop(i64 val) {
        if (-- cnt[val] == 0) {
            s0 -= 1;
            s1 -= val;
            s2 -= val * val;
        }
    }
    inline void modify(int u) {
        if (vis[u] ^= 1) {
            push(va[u]);
        } else {
            pop(va[u]);
        }
    }
    inline void modify(int u, int v) {
        for (; u != v; u = fath[u]) {
            modify(u);
        }
    }
    void move_to(int new_u, int new_v) {
        int u = get_lca(now_u, new_u);
        modify(now_u, u);
        modify(new_u, u);
        now_u = new_u;
        int v = get_lca(now_v, new_v);
        modify(now_v, v);
        modify(new_v, v);
        now_v = new_v;
    }
    f64 query() {
        int x = get_lca(now_u, now_v);
        modify(x);
        f64 tmp = 1.0 / s0;
        tmp = (s2 - tmp * s1 * s1) * tmp;
        modify(x);
        return tmp;
    }

    void main() {
        dfs_block(1);
        for (int i = 1; i <= dfn_; i ++) {
            int u = id[i];
            if (u == 1 || hei[u] == H) {
                bel[u] = ++ Bn;
            } else {
                bel[u] = bel[fath[u]];
            }
        }
        for (int i = 1; i <= Q; i ++) {
            q[i].normalize();
        }
        sort(q + 1, q + 1 + Q);
        now_u = now_v = 1;
        for (int i = 1; i <= Q; i ++) {
            move_to(q[i].u, q[i].v);
            qans[q[i].t] = query();
        }
    }
}
namespace Task3 {
    int Q, qt[MAX_N], qnext[MAX_N], qlast[MAX_N];
    i64 s[MAX_N][3];
    set<int> tt[MAX_N];
    inline void modify(int t, i64 a0, i64 a1, i64 a2) {
        for (; t <= M; t += t & -t) {
            s[t][0] += a0;
            s[t][1] += a1;
            s[t][2] += a2;
        }
    }
    void push(int u) {
        i64 a = va[u];
        int t = vt[u];
        auto it = tt[a].insert(t).first;
        if (it == tt[a].begin()) {
            modify(t, 1, a, a * a);
            if (++ it != tt[a].end()) {
                modify(*it, -1, -a, -a * a);
            }
        }
    }
    void pop(int u) {
        i64 a = va[u];
        int t = vt[u];
        auto it = tt[a].find(t);
        if (it == tt[a].begin()) {
            modify(t, -1, -a, -a * a);
            if (++ it != tt[a].end()) {
                modify(*it, 1, a, a * a);
            }
        }
        tt[a].erase(t);
    }
    f64 query(int t) {
        i64 s0 = 0, s1 = 0, s2 = 0;
        for (; t >= 1; t -= t & -t) {
            s0 += s[t][0];
            s1 += s[t][1];
            s2 += s[t][2];
        }
        f64 tmp = 1.0 / s0;
        tmp = (s2 - tmp * s1 * s1) * tmp;
        return tmp;
    }
    void add_query(int u, int t) {
        qt[++ Q] = t;
        qnext[Q] = qlast[u];
        qlast[u] = Q;
    }
    void dfs_solve(int u, int kp) {
        for (int v = trs[u]; v; v = trb[v]) {
            if (v != son[u]) {
                dfs_solve(v, 0);
            }
        }
        if (son[u]) {
            dfs_solve(son[u], 1);
        }
        for (int v = trs[u]; v; v = trb[v]) {
            if (v == son[u]) continue;
            int il = dfn[v][0], ir = dfn[v][1];
            for (int i = il; i <= ir; i ++) {
                push(id[i]);
            }
        }
        push(u);
        for (int i = qlast[u]; i; i = qnext[i]) {
            qans[qt[i]] = query(qt[i]);
        }
        if (kp) return;
        int il = dfn[u][0], ir = dfn[u][1];
        for (int i = il; i <= ir; i ++) {
            pop(id[i]);
        }
    }
    void main() {
        dfs_solve(1, 1);
    }
}


int main() {
    M = read_int();
    va[1] = read_int();
    vt[1] = 1;
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        if (op == 1) {
            int x = read_int();
            int y = read_int();
            int fa = read_int();
            add_vertex(x, y, fa, i);
        } else if (op == 2) {
            int x = read_int();
            int y = read_int();
            Task2::add_query(x, y, i);
        } else if (op == 3) {
            int x = read_int();
            Task3::add_query(x, i);
        }
        qans[i] = -1;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    Task2::main();
    Task3::main();
    for (int i = 1; i <= M; i ++) {
        if (qans[i] != -1) {
            printf("%.7lf\n", qans[i]);
        }
    }
    return 0;
}