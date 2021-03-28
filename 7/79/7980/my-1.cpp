#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_SEG = 6e7 + 5;
const int INF32 = 1e9;

int Ty, N, M, ans, v_now, v_tot;

int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int siz[MAX_N], gc, moth[MAX_N], lev[MAX_N];
int dis[20][MAX_N], d_max[MAX_N];

int seg_color[MAX_N], seg_root[MAX_N], seg_total;
struct SegmentNode {
    int ls, rs, val;
} node[MAX_SEG];

void segment_modify(int &i, int l, int r, int pos, int val) {
    node[++ seg_total] = node[i], i = seg_total;
    if (l == r) return (void)(node[i].val += val);
    int mid = l + r >> 1;
    pos <= mid ? 
    segment_modify(node[i].ls, l, mid, pos, val) :
    segment_modify(node[i].rs, mid + 1, r, pos, val);
    node[i].val = node[node[i].ls].val + node[node[i].rs].val;
}
int segment_query_left(int i, int l, int r) {
    if (!node[i].val) return INF32;
    while (l < r) {
        node[node[i].ls].val ? 
        (i = node[i].ls, r = l + r >> 1) :
        (i = node[i].rs, l = l + r + 2 >> 1);
    }
    return l;
}
int segment_query_val(int i, int l, int r, int pos) {
    while (i && l < r) {
        pos <= l + r >> 1 ? 
        (i = node[i].ls, r = l + r >> 1) :
        (i = node[i].rs, l = l + r + 2 >> 1);
    }
    return node[i].val;
}

void dfs_find_gc(int u, int fa, int n) {
    int ms = 0;
    siz[u] = 1;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!moth[v] && v != fa) {
            dfs_find_gc(v, u, n);
            siz[u] += siz[v];
            ms = ms < siz[v] ? siz[v] : ms;
        }
    }
    ms = ms < n - siz[u] ? n - siz[u] : ms;
    gc = ms << 1 <= n ? u : gc;
}
void dfs_calcul_dis(int u, int fa, int &d_max, int dis[]) {
    d_max = max(d_max, dis[u]);
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!moth[v] && v != fa) {
            dis[v] = dis[u] + 1;
            dfs_calcul_dis(v, u, d_max, dis);
        }
    }
}
void conq_build(int u, int mo, int n) {
    gc = 0, dfs_find_gc(u, 0, n);
    moth[u = gc] = mo;
    lev[u] = mo > 0 ? lev[mo] + 1 : 0;
    dfs_calcul_dis(u, 0, d_max[u], dis[lev[u]]);
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!moth[v]) {
            int sz = siz[v] < siz[u] ? siz[v] : n - siz[u];
            conq_build(v, u, sz);
        }
    }
}
void conq_modify(int u) {
    v_tot ++;
    seg_color[v_tot] = seg_color[v_now];
    int uc = segment_query_val(seg_color[v_tot], 1, N, u) ? 1 : -1;
    segment_modify(seg_color[v_tot], 1, N, u, uc);
    seg_root[v_tot] = seg_root[v_now];
    for (int v = u; v > 0; v = moth[v]) {
        int rt = segment_query_val(seg_root[v_now], 1, N, v), rt_ = rt;
        segment_modify(rt, 0, d_max[v], dis[lev[v]][u], uc);
        segment_modify(seg_root[v_tot], 1, N, v, rt - rt_);
    }
    v_now = v_tot;
}
int conq_query(int u) {
    int res = INF32;
    for (int v = u; v > 0; v = moth[v]) {
        int rt = segment_query_val(seg_root[v_now], 1, N, v);
        int d = segment_query_left(rt, 0, d_max[v]);
        res = min(res, d + dis[lev[v]][u]);
    }
    return res;
}

int main() {
    scanf("%d%d", &Ty, &N);
    for (int i = 1, j = 1, x, y; i < N; i ++) {
        scanf("%d%d", &x, &y);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    conq_build(1, -1, N);
    scanf("%d", &M);
    for (int i = 1, op, x; i <= M; i ++) {
        scanf("%d%d", &op, &x);
        x ^= Ty * ans;
        if (op == 1) {
            conq_modify(x);
        } else if (op == 2) {
            ans = conq_query(x);
            printf("%d\n", ans);
        } else {
            v_now = x;
        }
    }
    return 0;
}