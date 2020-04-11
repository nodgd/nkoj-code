#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_M = 400000 + 5;
const int INF32 = 999999999 + 999;

int N, M;
int elast[MAX_N], dis[MAX_N], fath[MAX_N];
int son[MAX_N], bro[MAX_N], dfi[MAX_N][2], dfi_;
int ans[MAX_N], root[MAX_N];
struct Edge {
    int y, d, next;
} e[MAX_M];
struct LeftistTree {    //小技巧：左偏树节点编号=有向边的编号
    int val, dis, ls, rs;
} node[MAX_M];

void add_edge(int &j, int x, int y, int z) {
    e[j].y = y;
    e[j].d = z;
    e[j].next = elast[x];
    elast[x] = j ++;
}

void dijkstra() {
    for (int i = 2; i <= N; i ++) {
        dis[i] = INF32;
    }
    priority_queue<pair<int, int>> pq;
    pq.push(make_pair(0, 1));
    while (pq.size()) {
        int u = pq.top().second;
        int d = -pq.top().first;
        pq.pop();
        if (d != dis[u]) {
            continue;
        }
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + e[j].d) {
                dis[v] = dis[u] + e[j].d;
                fath[v] = u;
                pq.push(make_pair(-dis[v], v));
            }
        }
    }
}

void dfs_init(int u) {
    dfi[u][0] = ++ dfi_;
    for (int v = son[u]; v; v = bro[v]) {
        dfs_init(v);
    }
    dfi[u][1] = dfi_;
}

void build_tree() { //建树，预处理DFS序数组
    for (int i = 2; i <= N; i ++) {
        bro[i] = son[fath[i]];
        son[fath[i]] = i;
    }
    dfs_init(1);
}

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
    //先枚举以u为端点的非树边
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fath[u] && fath[v] != u) {
            node[j].val = dis[v] + e[j].d + dis[u];
            node[j].dis = 1;
            root[u] = merge(root[u], j);
        }
    }
    //递归、合并儿子的状态
    for (int v = son[u]; v; v = bro[v]) {
        dfs_solve(v);
        root[u] = merge(root[u], root[v]);
    }
    //算u节点的答案
    int l = dfi[u][0], r = dfi[u][1];
    while (root[u]) {
        int y = e[root[u]].y;   //检查y是否在u子树中，如果在，就删
        if (l <= dfi[y][0] && dfi[y][0] <= r) {
            root[u] = merge(node[root[u]].ls, node[root[u]].rs);
        } else {
            break;
        }
    }
    ans[u] = root[u] ? node[root[u]].val - dis[u] : -1;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1, j = 1; i <= M; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        add_edge(j, x, y, z);
        add_edge(j, y, x, z);
    }
    dijkstra();
    build_tree();
    dfs_solve(1);
    for (int i = 2; i <= N; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}