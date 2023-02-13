#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef unsigned int u32;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
    i64 x = 0;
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
const int MAX_V = MAX_N * 20;
const int MAX_E = MAX_N * 60;
const int MAX_SEG = 6e7;

int N;
i64 eff[MAX_N];
int Et, etlast[MAX_N];
struct Edge_t {
    int y, next;
    i64 z;
} et[MAX_N << 1];
int moth[MAX_N], gc, siz[MAX_N], lev[MAX_N];
vector<pair<i64,int>> gver[MAX_N];
i64 gdis[20][MAX_N];

int V, Eg, eglast[MAX_V];
struct Edge_g {
    int x, y, next;
} eg[MAX_E];
int dfn[MAX_V], low[MAX_V], dfn_, K, gr[MAX_V], L, ins[MAX_V];
stack<int> st;

u32 root[MAX_V], total, total_;
struct SegmentNode {
    u32 ls, rs, cnt : 31, full : 1;
} node[MAX_SEG];

void add_edge_t(int x, int y, i64 z) {
    Et ++, et[Et].y = y, et[Et].z = z, et[Et].next = etlast[x], etlast[x] = Et;
    Et ++, et[Et].y = x, et[Et].z = z, et[Et].next = etlast[y], etlast[y] = Et;
}
void dfs_find_gc(int u, int fa, int n, int ms = 0) {
    siz[u] = 1;
    for (int j = etlast[u], v; j; j = et[j].next) {
        if (!lev[v = et[j].y] && v != fa) {
            dfs_find_gc(v, u, n);
            siz[u] += siz[v], ms = max(ms, siz[v]);
        }
    }
    ms = max(ms, n - siz[u]), gc = ms << 1 <= n ? u : gc;
}
void dfs_collect(int u, int fa, i64 gd[], vector<pair<i64,int>> &gv) {
    gv.push_back(make_pair(gd[u], u));
    for (int j = etlast[u], v; j; j = et[j].next) {
        if (!lev[v = et[j].y] && v != fa) {
            gd[v] = gd[u] + et[j].z;
            dfs_collect(v, u, gd, gv);
        }
    }
}
void add_edge_g(int x, int y) {
    Eg ++, eg[Eg].x = x, eg[Eg].y = y, eg[Eg].next = eglast[x], eglast[x] = Eg;
}
void conq_build(int u, int n, int mo) {
    if (n == 1) return;
    gc = 0, dfs_find_gc(u, 0, n);
    moth[u = gc] = mo, lev[u] = lev[mo] + 1;
    auto gd = gdis[lev[u] - 1];
    auto &gv = gver[u];
    dfs_collect(u, 0, gd, gv);
    sort(gv.begin(), gv.end());
    for (int i = 0; i < n; i ++) {
        add_edge_g(V + 1 + i, gv[i].second);
        if (i) add_edge_g(V + 1 + i, V + i);
    }
    for (int i = 0, v; i < n; i ++) {
        v = gv[i].second;
        if (eff[v] >= gd[v]) {
            int j = upper_bound(gv.begin(), gv.end(), make_pair(eff[v] - gd[v] + 1, 0)) - gv.begin() - 1;
            add_edge_g(v, V + 1 + j);
        }
    }
    V += n;
    for (int j = etlast[u], v; j; j = et[j].next) {
        if (!lev[v = et[j].y]) {
            int sz = siz[v] < siz[u] ? siz[v] : n - siz[u];
            conq_build(v, sz, u);
        }
    }
}

void dfs_tarjan(int u, int fa) {
    dfn[u] = low[u] = ++ dfn_;
    st.push(u), ins[u] = 1;
    for (int j = eglast[u], v; j; j = eg[j].next) {
        if (!dfn[v = eg[j].y]) {
            dfs_tarjan(v, u);
            low[u] = min(low[u], low[v]);
        } else if (ins[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] != low[u]) return;
    K ++;
    for (int v; st.size(); ) {
        v = st.top(), st.pop();
        gr[v] = K, ins[v] = 0;
        if (v == u) break;
    }
}

#define mid (l + r >> 1)
void segment_update(u32 i) {
    auto &ls = node[node[i].ls];
    auto &rs = node[node[i].rs];
    node[i].cnt = ls.cnt + rs.cnt;
    node[i].full = ls.full & rs.full;
}
void segment_insert(u32 &i, int l, int r, int mp, int mv) {
    i = i ? i : ++ total;
    if (l == r) return node[i].cnt += mv, node[i].full = 1, (void)0;
    mp <= mid ?
    segment_insert(node[i].ls, l, mid, mp, mv) :
    segment_insert(node[i].rs, mid + 1, r, mp, mv);
    segment_update(i);
}
void segment_merge(u32 &i1, u32 i2, int l, int r) {
    if (!i1 || !i2 || i1 == i2) return i1 |= i2, (void)0;
    if (node[i1].full) return;
    if (node[i2].full) return i1 = i2, void(0);
    if (i1 <= total_) node[++ total] = node[i1], i1 = total;
    segment_merge(node[i1].ls, node[i2].ls, l, mid);
    segment_merge(node[i1].rs, node[i2].rs, mid + 1, r);
    segment_update(i1);
}
#undef mid

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        eff[i] = read_int();
    }
    for (int i = 1; i < N; i ++) {
        i64 x = read_int(), y = read_int(), z = read_int();
        add_edge_t(x, y, z);
    }
    V = N, conq_build(1, N, 0);
    for (int i = 1; i <= V; i ++) {
        if (!dfn[i]) dfs_tarjan(i, 0);
        eglast[i] = 0, low[i] = 0;
    }
    for (int i = 1; i <= Eg; i ++) {
        eg[i].x = gr[eg[i].x];
        eg[i].y = gr[eg[i].y];
        if (eg[i].x != eg[i].y) {
            eg[i].next = eglast[eg[i].x];
            eglast[eg[i].x] = i;
        }
    }
    for (int i = 1; i <= N; i ++) {
        low[gr[i]] ++;
    }
    for (int i = 1; i <= K; i ++) {
        if (low[i]) ins[i] = ++ L;
    }
    for (int i = 1; i <= K; i ++) {
        if (low[i]) segment_insert(root[i], 1, L, ins[i], low[i]);
    }
    for (int u = 1; u <= K; u ++) {
        total_ = total;
        for (int j = eglast[u], v; j; j = eg[j].next) {
            if (eglast[v = eg[j].y] != u) {
                eglast[v] = u;
                segment_merge(root[u], root[v], 1, L);
            }
        }
        eglast[u] = 0;
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", (int)node[root[gr[i]]].cnt, i < N ? ' ' : '\n');
    }
    return 0;
}