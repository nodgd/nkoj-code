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
const int MAX_M = 400000 + 5;
const int INF32 = 999999999 + 999;

int N, M;
int elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_M];
int dis[MAX_N], pre[MAX_N], ans[MAX_N];
int son[MAX_N], bro[MAX_N], dfi_, dfi[MAX_N][2];

inline void add_edge(int &j, int x, int y, int z) {
    e[j].y = y;
    e[j].z = z;
    e[j].next = elast[x];
    elast[x] = j ++;
    e[j].y = x;
    e[j].z = z;
    e[j].next = elast[y];
    elast[y] = j ++;
}

void dijkstra() {
    for (int i = 2; i <= N; i ++) {
        dis[i] = INF32;
    }
    priority_queue<pair<int, int>> pq;
    pq.push(make_pair(0, 1));
    while (pq.size()) {
        int d = -pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d != dis[u]) {
            continue;
        }
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z;
                pre[v] = j;
                pq.push(make_pair(-dis[v], v));
            }
        }
    }
}

int root[MAX_N];
struct LeftistNode {
    int val, dis, ls, rs;
} node[MAX_M];

int merge(int i, int j) {
    if (!i || !j) {
        return i + j;
    }
    if (node[i].val > node[j].val) {
        swap(i, j);
    }
    node[i].rs = merge(node[i].rs, j);
    if (node[node[i].ls].dis < node[node[i].rs].dis) {
        swap(node[i].ls, node[i].rs);
    }
    node[i].dis = node[node[i].rs].dis + 1;
    return i;
}

void dfs_solve(int u) {
    dfi[u][0] = ++ dfi_;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (pre[v] == j) {
            dfs_solve(v);
            root[u] = merge(root[u], root[v]);
        } else if (j ^ pre[u] ^ 1) {
            node[j].val = dis[v] + dis[u] + e[j].z;
            node[j].dis = 1;
            root[u] = merge(root[u], j);
        }
    }
    dfi[u][1] = dfi_;
    if (u > 1) {
        int l = dfi[u][0], r = dfi[u][1];
        while (root[u]) {
            int i = dfi[e[root[u]].y][0];
            if (l <= i && i <= r) {
                root[u] = merge(node[root[u]].ls, node[root[u]].rs);
            } else {
                break;
            }
        }
        ans[u] = root[u] ? node[root[u]].val - dis[u] : -1;
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1, j = 2; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        add_edge(j, x, y, z);
    }
    dijkstra();
    dfs_solve(1);
    for (int i = 2; i <= N; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}