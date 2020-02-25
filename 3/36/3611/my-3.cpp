#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 850 + 5;
const int MAX_E = 17000 + 5;
const int INF32 = 999999999;

int N, M;
int v[MAX_N], vv[MAX_N], vis[MAX_N], vis_;
set<int> ans;

int S, T, E;
int elast[MAX_N], ecur[MAX_N], dis[MAX_N], gap[MAX_N];
struct Edge {
    int y, c, next;
} e[MAX_E];

inline void add_edge(int a, int b, int c) {
    e[E].y = b;
    e[E].c = c;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].c = c;
    e[E].next = elast[b];
    elast[b] = E ++;
}

void bfs() {
    for (int i = 1; i <= N; i ++) {
        dis[i] = N;
        gap[i] = 0;
        ecur[i] = elast[i];
    }
    gap[0] = 0;
    dis[T] = 0;
    queue<int> q;
    q.push(T);
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        gap[dis[i]] ++;
    }
}

int isap(int u, int flow) {
    if (u == T) {
        return flow;
    }
    int flow_now = 0;
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c && dis[u] == dis[v] + 1) {
            int f = isap(v, min(flow - flow_now, e[j].c));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
            if (flow_now == flow || dis[S] == N) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = N;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

void dfs(int u) {
    vis[u] = vis_;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c && vis[v] != vis_) {
            dfs(v);
        }
    }
}

void solve(int l, int r) {
    //点集 = {v[l], ... , v[r]}
    if (l == r) {
        return;
    }

    //任选两个点跑最大流
    S = v[l];
    T = v[r];
    for (int i = 2; i < E; i += 2) {  //恢复每条边的容量
        int c = e[i].c + e[i + 1].c >> 1;
        e[i].c = c;
        e[i + 1].c = c;
    }
    int flow = 0;
    for (bfs(); dis[S] < N; flow += isap(S, INF32));
    ans.insert(flow);

    //划分点集，继续分治
    vis_ ++;
    dfs(S);
    int i = l, j = r;
    for (int k = l; k <= r; k ++) {
        if (vis[v[k]] == vis_) {
            vv[i ++] = v[k];
        } else {
            vv[j --] = v[k];
        }
    }
    for (int i = l; i <= r; i ++) {
        v[i] = vv[i];
    }
    solve(l, i - 1);
    solve(j + 1, r);
}

int main() {
    scanf("%d%d", &N, &M);
    E = 2;
    for (int i = 1; i <= M; i ++) {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        add_edge(a, b, c);
    }
    for (int i = 1; i <= N; i ++) {
        v[i] = i;
    }
    solve(1, N);
    printf("%d\n", ans.size());
    return 0;
}