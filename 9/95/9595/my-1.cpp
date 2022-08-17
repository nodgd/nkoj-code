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

int N, Q, B, K, ans;
int elast[MAX_N];
struct Edge {
    int x, y, next;
    bool operator < (const Edge &t) const {
        return x < t.x || x == t.x && y < t.y;
    }
} e[MAX_N << 1];
int dfn[MAX_N], dfn_, id[MAX_N];
int fath[MAX_N], dep[MAX_N], siz[MAX_N], son[MAX_N], anc[MAX_N];
int f[MAX_N];
int root[MAX_N], total;
struct SegmentNode {
    int ls, rs, sum;
} node[MAX_N * 21];
int s_top;
struct Interval {
    int l, r;
} q[MAX_N], s[MAX_N];

void dfs_tcp_1(int u, int fa) {
    id[dfn[u] = ++ dfn_] = u, f[dfn_] = dfn[fa];
    fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1;
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v] + 1;
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}
void dfs_tcp_2(int u, int anc_) {
    anc[u] = anc_;
    if (son[u]) dfs_tcp_2(son[u], anc_);
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fath[u] && v != son[u]) {
            dfs_tcp_2(v, v);
        }
    }
}
int get_lca(int u, int v) {
    while (anc[u] != anc[v]) {
        if (dep[anc[u]] > dep[anc[v]]) {
            u = fath[anc[u]];
        } else {
            v = fath[anc[v]];
        }
    }
    return dep[u] < dep[v] ? u : v;
}

#define mid (l + r >> 1)
void segment_modify(int &i, int l, int r, int pos, int val) {
    node[++ total] = node[i], node[i = total].sum += val;
    if (l == r) return;
    pos <= mid ?
    segment_modify(node[i].ls, l, mid, pos, val) :
    segment_modify(node[i].rs, mid + 1, r, pos, val);
}
int segment_query(int i0, int i1, int l, int r, int ql, int qr) {
    int res = node[i1].sum - node[i0].sum;
    if (ql <= l && r <= qr || !res) return res;
    res = ql <= mid ? segment_query(node[i0].ls, node[i1].ls, l, mid, ql, qr) : 0;
    res += mid < qr ? segment_query(node[i0].rs, node[i1].rs, mid + 1, r, ql, qr) : 0;
    return res;
}
#undef mid

int query_sum(Interval ii, Interval ff) {
    return segment_query(root[ii.l - 1], root[ii.r], 1, N, ff.l, ff.r);
}

int main() {
    N = read_int(), Q = read_int(), B = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        e[j ++] = (Edge) {x, y, 0};
        e[j ++] = (Edge) {y, x, 0};
    }
    sort(e + 1, e + 1 + (N - 1) * 2);
    for (int i = N - 1 << 1; i >= 1; i --) {
        e[i].next = elast[e[i].x];
        elast[e[i].x] = i;
    }
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 2; i <= N; i ++) {
        segment_modify(root[i] = root[i - 1], 1, N, f[i], 1);
    }
    for (; Q --; ans *= B) {
        K = read_int();
        for (int i = 1; i <= K; i ++) {
            q[i].l = read_int() ^ ans;
            q[i].r = read_int() ^ ans;
        }
        ans = s_top = 0;
        for (int i = 1; i <= K; i ++) {
            int x = get_lca(id[q[i].l], id[q[i].r]);
            x = dfn[x] < q[i].l ? dfn[x] : dfn[fath[x]];
            ans += q[i].r - q[i].l + 1;
            ans -= query_sum(q[i], q[i]);
            for (; s_top; s_top --) {
                ans -= query_sum(q[i], s[s_top]);
                if (x >= s[s_top].l) break;
            }
            s[++ s_top] = q[i];
        }
        printf("%d\n", ans);
    }
    return 0;
}