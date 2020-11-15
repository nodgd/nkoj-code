#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 1000 + 15;
const int MAX_V = 12000 + 15;
const int MAX_E = 48000 + 15;
const i64 INF64 = 1e18;

int N, Sx, Sy, Tx, Ty;
int ax0[MAX_N], ay0[MAX_N], ax1[MAX_N], ay1[MAX_N];

int X, xv[MAX_N << 1], Y, yv[MAX_N << 1];
int V, id[1 << 22 | 5], vp[MAX_V], vp_[MAX_V];
int ai[MAX_N], seg[1 << 13 | 5];

int E, elast[MAX_V];
struct Edge {
    int y, z, next;
} e[MAX_E];
i64 dis[MAX_V];

void discretization() {
    X = Y = 0;
    for (int i = 1; i <= N; i ++) {
        xv[++ X] = ax0[i], xv[++ X] = ax1[i];
        yv[++ Y] = ay0[i], yv[++ Y] = ay1[i];
    }
    sort(xv + 1, xv + 1 + X);
    X = unique(xv + 1, xv + 1 + X) - xv - 1;
    sort(yv + 1, yv + 1 + Y);
    Y = unique(yv + 1, yv + 1 + Y) - yv - 1;
    for (int i = 1; i <= N; i ++) {
        ax0[i] = lower_bound(xv + 1, xv + 1 + X, ax0[i]) - xv;
        ax1[i] = lower_bound(xv + 1, xv + 1 + X, ax1[i]) - xv;
        ay0[i] = lower_bound(yv + 1, yv + 1 + Y, ay0[i]) - yv;
        ay1[i] = lower_bound(yv + 1, yv + 1 + Y, ay1[i]) - yv;
    }
    Sx = lower_bound(xv + 1, xv + 1 + X, Sx) - xv;
    Tx = lower_bound(xv + 1, xv + 1 + X, Tx) - xv;
    Sy = lower_bound(yv + 1, yv + 1 + Y, Sy) - yv;
    Ty = lower_bound(yv + 1, yv + 1 + Y, Ty) - yv;
}
inline int get_id(int x, int y) {
    int t = x << 11 | y;
    if (!id[t]) vp[id[t] = ++ V] = t;
    return id[t];
}
inline void add_edge(int u, int v) {
    int w = abs(xv[vp[u] >> 11] - xv[vp[v] >> 11]) + abs(yv[vp[u] & 2047] - yv[vp[v] & 2047]);
    e[++ E].y = v, e[E].z = w, e[E].next = elast[u], elast[u] = E;
    e[++ E].y = u, e[E].z = w, e[E].next = elast[v], elast[v] = E;
}
#define mid (l + r >> 1)
void segment_build(int i, int l, int r) {
    seg[i] = 0;
    if (l == r) return;
    segment_build(i << 1, l, mid);
    segment_build(i << 1 | 1, mid + 1, r);
}
void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) return seg[i] = mv, (void)0;
    if (seg[i]) seg[i << 1] = seg[i << 1 | 1] = seg[i], seg[i] = 0;
    if (ml <= mid) segment_modify(i << 1, l, mid, ml, mr, mv);
    if (mid + 1 <= mr) segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
}
int segment_query(int i, int l, int r, int qp) {
    if (l == r || seg[i]) return seg[i];
    return qp <= mid ? 
    segment_query(i << 1, l, mid, qp) :
    segment_query(i << 1 | 1, mid + 1, r, qp);
}
#undef mid
bool cmp_by_x0(int i, int j) {
    return ax0[i] < ax0[j];
}
bool cmp_by_y0(int i, int j) {
    return ay0[i] < ay0[j];
}
void build_graph() {
    V = E = 0;
    for (int i = 1; i <= N; i ++) {
        get_id(ax0[i], ay0[i]), get_id(ax0[i], ay1[i]);
        get_id(ax1[i], ay0[i]), get_id(ax1[i], ay1[i]);
    }
    for (int i = 1; i <= N; i ++) ai[i] = i;
    sort(ai + 1, ai + 1 + N, cmp_by_x0);
    segment_build(1, 1, Y);
    for (int ii = 1; ii <= N; ii ++) {
        int i = ai[ii], x;
        if (x = segment_query(1, 1, Y, ay0[i])) add_edge(get_id(ax0[i], ay0[i]), get_id(x, ay0[i]));
        if (x = segment_query(1, 1, Y, ay1[i])) add_edge(get_id(ax0[i], ay1[i]), get_id(x, ay1[i]));
        segment_modify(1, 1, Y, ay0[i], ay1[i], ax1[i]);
    }
    segment_build(1, 1, Y);
    for (int ii = N; ii >= 1; ii --) {
        int i = ai[ii], x;
        if (x = segment_query(1, 1, Y, ay0[i])) add_edge(get_id(ax1[i], ay0[i]), get_id(x, ay0[i]));
        if (x = segment_query(1, 1, Y, ay1[i])) add_edge(get_id(ax1[i], ay1[i]), get_id(x, ay1[i]));
        segment_modify(1, 1, Y, ay0[i], ay1[i], ax0[i]);
    }
    sort(ai + 1, ai + 1 + N, cmp_by_y0);
    segment_build(1, 1, X);
    for (int ii = 1; ii <= N; ii ++) {
        int i = ai[ii], y;
        if (y = segment_query(1, 1, X, ax0[i])) add_edge(get_id(ax0[i], ay0[i]), get_id(ax0[i], y));
        if (y = segment_query(1, 1, X, ax1[i])) add_edge(get_id(ax1[i], ay0[i]), get_id(ax1[i], y));
        segment_modify(1, 1, X, ax0[i], ax1[i], ay1[i]);
    }
    segment_build(1, 1, X);
    for (int ii = N; ii >= 1; ii --) {
        int i = ai[ii], y;
        if (y = segment_query(1, 1, X, ax0[i])) add_edge(get_id(ax0[i], ay1[i]), get_id(ax0[i], y));
        if (y = segment_query(1, 1, X, ax1[i])) add_edge(get_id(ax1[i], ay1[i]), get_id(ax1[i], y));
        segment_modify(1, 1, X, ax0[i], ax1[i], ay0[i]);
    }
    for (int i = 1; i <= V; i ++) vp_[i] = vp[i];
    sort(vp_ + 1, vp_ + 1 + V);
    for (int i = 1, l, r, u, v; i <= N; i ++) {
        l = lower_bound(vp_ + 1, vp_ + 1 + V, ax0[i] << 11 | ay0[i]) - vp_;
        r = lower_bound(vp_ + 1, vp_ + 1 + V, ax0[i] << 11 | ay1[i]) - vp_;
        u = get_id(vp_[l] >> 11, vp_[l] & 2047);
        for (int j = l + 1; j <= r; j ++, u = v) {
            v = get_id(vp_[j] >> 11, vp_[j] & 2047);
            add_edge(u, v);
        }
        l = lower_bound(vp_ + 1, vp_ + 1 + V, ax1[i] << 11 | ay0[i]) - vp_;
        r = lower_bound(vp_ + 1, vp_ + 1 + V, ax1[i] << 11 | ay1[i]) - vp_;
        u = get_id(vp_[l] >> 11, vp_[l] & 2047);
        for (int j = l + 1; j <= r; j ++, u = v) {
            v = get_id(vp_[j] >> 11, vp_[j] & 2047);
            add_edge(u, v);
        }
    }
    for (int i = 1; i <= V; i ++) vp_[i] = vp[i] >> 11 | (vp[i] & 2047) << 11;
    sort(vp_ + 1, vp_ + 1 + V);
    for (int i = 1, l, r, u, v; i <= N; i ++) {
        l = lower_bound(vp_ + 1, vp_ + 1 + V, ay0[i] << 11 | ax0[i]) - vp_;
        r = lower_bound(vp_ + 1, vp_ + 1 + V, ay0[i] << 11 | ax1[i]) - vp_;
        u = get_id(vp_[l] & 2047, vp_[l] >> 11);
        for (int j = l + 1; j <= r; j ++, u = v) {
            v = get_id(vp_[j] & 2047, vp_[j] >> 11);
            add_edge(u, v);
        }
        l = lower_bound(vp_ + 1, vp_ + 1 + V, ay1[i] << 11 | ax0[i]) - vp_;
        r = lower_bound(vp_ + 1, vp_ + 1 + V, ay1[i] << 11 | ax1[i]) - vp_;
        u = get_id(vp_[l] & 2047, vp_[l] >> 11);
        for (int j = l + 1; j <= r; j ++, u = v) {
            v = get_id(vp_[j] & 2047, vp_[j] >> 11);
            add_edge(u, v);
        }
    }
}
void dijkstra() {
    for (int i = 1; i <= V; i ++) dis[i] = INF64;
    priority_queue<pair<i64,int>> pq;
    int s = get_id(Sx, Sy), t = get_id(Tx, Ty);
    pq.push(make_pair(-(dis[s] = 0), s));
    while (!pq.empty()) {
        pair<i64,int> tmp = pq.top();
        pq.pop();
        int u = tmp.second;
        if (-tmp.first != dis[u]) continue;
        if (u == t) break;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z;
                pq.push(make_pair(-dis[v], v));
            }
        }
    }
    printf(dis[t] < INF64 ? "%lld\n" : "No Path\n", dis[t]);
}
int main() {
    int Tt;
    scanf("%d", &Tt);
    while (Tt --) {
        scanf("%d%d%d%d", &Sx, &Sy, &Tx, &Ty);
        ax1[1] = ax0[1] = Sx, ay1[1] = ay0[1] = Sy;
        ax1[2] = ax0[2] = Tx, ay1[2] = ay0[2] = Ty;
        scanf("%d", &N), N += 2;
        for (int i = 3; i <= N; i ++) {
            scanf("%d%d%d%d", &ax0[i], &ay0[i], &ax1[i], &ay1[i]);
            if (ax0[i] > ax1[i]) swap(ax0[i], ax1[i]);
            if (ay0[i] > ay1[i]) swap(ay0[i], ay1[i]);
        }
        discretization();
        build_graph();
        dijkstra();
        for (int i = 1; i <= V; i ++) id[vp[i]] = 0;
        for (int i = 1; i <= V; i ++) elast[i] = 0;
    }
    return 0;
}