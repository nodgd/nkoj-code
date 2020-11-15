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

typedef double f64;

const int MAX_N = 100000 + 5;
const f64 EPS = 1e-6;

int N, Q;
struct Circle {
    int x, y, r;
    inline void read() {
        x = read_int();
        y = read_int();
        r = read_int();
    }
} a[MAX_N];

struct Node {
    int k, s;
} ev[MAX_N << 1];
bool cmp_by_s(const Node &p, const Node &q) {
    return p.s < q.s;
}
bool operator < (const Node &p, const Node &q) {
    if (p.k == q.k) {
        return p.s < q.s;
    } else {
        long long d = 1ll * (a[p.k].x - a[q.k].x) * (a[p.k].x - a[q.k].x)
                    + 1ll * (a[p.k].y - a[q.k].y) * (a[p.k].y - a[q.k].y);
        int r = max(a[p.k].r, a[q.k].r);
        if (d > 1ll * r * r) {
            return a[p.k].y < a[q.k].y;
        } else {
            return a[p.k].r * p.s < a[q.k].r * q.s;
        }
    }
}
set<Node> cs;
set<Node>::iterator it;

int fath[MAX_N], trs[MAX_N], trb[MAX_N];
int dep[MAX_N], siz[MAX_N], son[MAX_N], anc[MAX_N];
void dfs_tcp_1(int u) {
    siz[u] = 1;
    dep[u] = dep[fath[u]] + 1;
    for (int v = trs[u]; v; v = trb[v]) {
        dfs_tcp_1(v);
        siz[u] += siz[v];
        son[u] = siz[son[u]] < siz[v] ? v : son[u];
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    if (son[u]) {
        dfs_tcp_2(son[u], anc_);
    }
    for (int v = trs[u]; v; v = trb[v]) {
        if (v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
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

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].read();
        ev[i * 2 - 1] = (Node) {i, a[i].x - a[i].r};
        ev[i * 2 - 0] = (Node) {i, a[i].x + a[i].r};
    }
    sort(ev + 1, ev + 1 + N + N, cmp_by_s);
    for (int i = 1; i <= N + N; i ++) {
        int k = ev[i].k;
        if (ev[i].s == a[k].x - a[k].r) {
            cs.insert((Node) {k, -1});
            it = ++ cs.insert((Node) {k, 1}).first;
            fath[k] = it == cs.end() ? N + 1 : it->s == 1 ? it->k : fath[it->k];
            trb[k] = trs[fath[k]];
            trs[fath[k]] = k;
        } else {
            cs.erase((Node) {k, 1});
            cs.erase((Node) {k, -1});
        }
    }
    dfs_tcp_1(N + 1);
    dfs_tcp_2(N + 1, N + 1);
    Q = read_int();
    while (Q --) {
        int u = read_int();
        int v = read_int();
        int w = get_lca(u, v);
        printf("%d\n", dep[u] + dep[v] - dep[w] * 2 - (u != w && v != w) - 1);
    }
    return 0;
}