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
const int MAX_SEG = 20000000 + 5;

int N, M;
int elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
int fath[MAX_N], siz[MAX_N], depth[MAX_N];
int son[MAX_N], anc[MAX_N];
int W, wr[MAX_N], ans[MAX_N];
vector<int> aw[MAX_N];
int total_node;
struct SegmentNode {
    int ls, rs, max;
} node[MAX_SEG];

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

inline void segment_update(int i) {
    node[i].max = max(node[node[i].ls].max, node[node[i].rs].max);
}
void segment_insert(int &i, int l, int r, int pos, int val) {
    i = i ? i : ++ total_node;
    if (l == r) {
        node[i].max += val;
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_insert(node[i].ls, l, mid, pos, val);
    } else {
        segment_insert(node[i].rs, mid + 1, r, pos, val);
    }
    segment_update(i);
}
void segment_merge(int &i1, int i2, int l, int r) {
    if (!i1 || !i2) {
        i1 |= i2;
        return;
    }
    if (l == r) {
        node[i1].max += node[i2].max;
        return;
    }
    int mid = l + r >> 1;
    segment_merge(node[i1].ls, node[i2].ls, l, mid);
    segment_merge(node[i1].rs, node[i2].rs, mid + 1, r);
    segment_update(i1);
}
int segment_query(int i, int l, int r) {
    if (l == r) {
        return l;
    }
    int mid = l + r >> 1;
    if (node[i].max == node[node[i].ls].max) {
        return segment_query(node[i].ls, l, mid);
    } else {
        return segment_query(node[i].rs, mid + 1, r);
    }
}
int dfs_merge(int u) {
    int rt = 0;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fath[u]) {
            int rt_v = dfs_merge(v);
            segment_merge(rt, rt_v, 1, N);
        }
    }
    for (int w: aw[u]) {
        int pos = lower_bound(wr + 1, wr + 1 + W, abs(w)) - wr;
        int cnt = w > 0 ? 1 : -1;
        segment_insert(rt, 1, N, pos, cnt);
    }
    ans[u] = node[rt].max ? wr[segment_query(rt, 1, N)] : 0;
    return rt;
}

int main() {
    N = read_int();
    M = read_int();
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
    for (int i = 1; i <= M; i ++) {
        int u = read_int();
        int v = read_int();
        int w = read_int();
        int t = get_lca(u, v);
        aw[u].push_back(w);
        aw[v].push_back(w);
        aw[t].push_back(-w);
        aw[fath[t]].push_back(-w);
        wr[i] = w;
    }
    sort(wr + 1, wr + 1 + M);
    W = unique(wr + 1, wr + 1 + M) - wr - 1;
    dfs_merge(1);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}