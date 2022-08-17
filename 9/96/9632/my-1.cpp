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

const int MAX_N = 100000 + 15;

int N, M, E = 2;
int elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
int dfn[MAX_N], dfn_, low[MAX_N];
int s[MAX_N], s_top, K, gro[MAX_N];
int eid[MAX_N][2], ans;
int S, T, dis[MAX_N], pre[MAX_N];
int q[MAX_N], qh, qt;

void add_edge(int x, int y, int z, int z_ = 0) {
    e[E].y = y, e[E].z = z, e[E].next = elast[x], elast[x] = E ++;
    e[E].y = x, e[E].z = z_, e[E].next = elast[y], elast[y] = E ++;
}
void edge_umin(int &i, int j) {
    i = !i || e[i].z > e[j].z || e[i].z == e[j].z && i > j ? j : i;
}
void edge_umax(int &i, int j) {
    i = !i || e[i].z < e[j].z || e[i].z == e[j].z && i < j ? j : i;
}
void dfs_tarjan(int u, int fa) {
    dfn[u] = low[u] = ++ dfn_;
    s[++ s_top] = u;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!dfn[v = e[j].y]) {
            dfs_tarjan(v, u);
            low[u] = min(low[u], low[v]);
        } else if (v != fa) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (low[u] < dfn[u]) return;
    for (int x = !++ K; x != u; gro[x = s[s_top --]] = K);
}
void flow_forward() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = T, pre[i] = 0;
    }
    dis[q[qt = 1, qh = 0] = S] = 0;
    while (qh != qt) {
        int u = q[qh ++];
        for (int j = elast[u], v; j; j = e[j].next) {
            if (e[j].z && dis[v = e[j].y] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                pre[v] = j;
                q[qt ++] = v;
            }
        }
    }
    for (int u = T; u && u != S; u = e[pre[u] ^ 1].y) {
        e[pre[u]].z --, e[pre[u] ^ 1].z ++;
    }
}
void flow_backward(vector<int> &p) {
    for (int u = S, j; u != T; u = e[j].y) {
        if (u != S) p.push_back(u);
        for (j = elast[u]; j && e[j].z; j = e[j].next);
        e[j].z = e[j ^ 1].z = 1;
    }
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int(), z = read_int();
        add_edge(x, y, z, z);
    }
    dfs_tarjan(1, 0);
    for (int i = 2; i <= M << 1; i += 2) {
        int x = e[i ^ 1].y, y = e[i].y, k = gro[x];
        if (k != gro[y]) continue;
        edge_umin(eid[k][0], i);
        edge_umax(eid[k][1], i);
    }
    ans = -1;
    for (int i = K; i >= 1; i --) {
        int t = e[eid[i][1]].z - e[eid[i][0]].z;
        if (ans < t) ans = t, K = i;
    }
    for (int i = 1; i <= N; i ++) {
        elast[i] = 0;
    }
    S = N + 1, T = N + 2;
    for (int i = 2; i <= M << 1; i += 2) {
        int x = e[i ^ 1].y, y = e[i].y;
        if (gro[x] != K || gro[y] != K) continue;
        if (i == eid[K][0]) {
            add_edge(S, x, 1);
            add_edge(S, y, 1);
        } else if (i == eid[K][1]) {
            add_edge(x, T, 1);
            add_edge(y, T, 1);
        } else {
            e[i].z = e[i ^ 1].z = 1;
            e[i].next = elast[x], elast[x] = i;
            e[i ^ 1].next = elast[y], elast[y] = i ^ 1;
        }
    }
    flow_forward();
    flow_forward();
    vector<int> pth;
    flow_backward(pth);
    reverse(pth.begin(), pth.end());
    flow_backward(pth);
    printf("%d\n", ans);
    int k = pth.size();
    printf("%d\n", k);
    for (int i = 0; i < k; i ++) {
        printf("%d%c", pth[i], i + 1 < k ? ' ' : '\n');
    }
    return 0;
}