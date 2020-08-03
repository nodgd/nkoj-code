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

const int MAX_N = 200000 + 5;
const int MAX_E = 600000 + 5;
const int MAX_SEG = 1 << 19 | 5;

int N, M;
int w[MAX_N], elast[MAX_N];
i64 dis[MAX_N], ans;
struct Edge {
    int y, z, next;
} e[MAX_E];
int ver[MAX_N], vpos[MAX_N];
int di[MAX_N], dpre[MAX_N], son[MAX_N], bro[MAX_N];
int LG, depth[MAX_N], fath[MAX_N][20];

int get_lca(int u, int v) {
    swap(u, depth[u] > depth[v] ? u : v);
    for (int j = LG; j >= 0; j --) {
        if (depth[fath[u][j]] >= depth[v]) {
            u = fath[u][j];
        }
    }
    if (u == v) {
        return u;
    }
    for (int j = LG; j >= 0; j --) {
        if (fath[u][j] != fath[v][j]) {
            u = fath[u][j], v = fath[v][j];
        }
    }
    return fath[u][0];
}
void dijkstra() {
    for (int i = 1; i <= N; i ++) {
        dis[i] = 1e18;
    }
    dis[1] = 0;
    priority_queue<pair<i64,int>> pq;
    pq.push(make_pair(0ll, 1));
    int k = 0; 
    while (!pq.empty()) {
        auto tmp = pq.top();
        pq.pop();
        int u = tmp.second;
        if (-tmp.first != dis[u]) {
            continue;
        }
        int fa = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z;
                pq.push(make_pair(-dis[v], v));
            } else if (dis[u] == dis[v] + e[j].z) {
                di[u] += v != dpre[u];
                dpre[u] = v;
                fa = fa  ? get_lca(fa, v) : v;
            }
        }
        ver[++ k] = u;
        vpos[u] = k;
        bro[u] = son[fa];
        son[fa] = u;
        depth[u] = depth[fa] + 1;
        fath[u][0] = fa;
        for (int j = 1; ; j ++) {
            if (!(fath[u][j] = fath[fath[u][j - 1]][j - 1])) {
                LG = max(LG, j - 1);
                break;
            }
        }
    }
}

int seg[MAX_SEG];
void segment_build(int i, int l, int r) {
    if (l == r) {
        seg[i] = w[ver[l]];
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        seg[i] = min(seg[i << 1], seg[i << 1 | 1]);
    }
}
void segment_modify(int i, int l, int r, int pos, int val) {
    if (l == r) {
        seg[i] = val;
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_modify(i << 1, l, mid, pos, val);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, pos, val);
    }
    seg[i] = min(seg[i << 1], seg[i << 1 | 1]);
}
int segment_query(int i, int l, int r, int max_dis) {
    if (dis[ver[r]] <= max_dis) {
        return seg[i];
    }
    int mid = l + r >> 1;
    int res = segment_query(i << 1, l, mid, max_dis);
    if (dis[ver[mid + 1]] <= max_dis) {
        res = min(res, segment_query(i << 1 | 1, mid + 1, r, max_dis));
    }
    return res;
}

void dfs(int u) {
    if (di[u] == 1) {
        ans += segment_query(1, 1, N, dis[u] - 1);
    }
    if (u != 1) {
        segment_modify(1, 1, N, vpos[u], INT_MAX);
    }
    for (int v = son[u]; v; v = bro[v]) {
        dfs(v);
    }
    if (u != 1) {
        segment_modify(1, 1, N, vpos[u], w[u]);
    }
}
int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        w[i] = read_int();
    }
    for (int i = 1, j = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        e[j].y = y;
        e[j].z = z;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].z = z;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    dijkstra();
    segment_build(1, 1, N);
    dfs(1);
    printf("%lld\n", ans);
    return 0;
}