#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 20 + 5;
const int MAX_V = 10000 + 5;
const int MAX_E = 80000 + 5;
const int INF32 = 999999999;

int N, M, K;
struct Ship {
    int h, r, s[MAX_N];
} sh[MAX_N];

int S, T, V, E, max_flow;
int elast[MAX_V], ecur[MAX_V], dis[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

inline void add_edge(int a, int b, int c) {
    e[E].y = b;
    e[E].c = c;
    e[E].next = elast[a];
    elast[a] = E ++;
    e[E].y = a;
    e[E].c = 0;
    e[E].next = elast[b];
    elast[b] = E ++;
}

bool bfs() {
    for (int i = 1; i <= V; i ++) {
        dis[i] = V;
        ecur[i] = elast[i];
    }
    dis[T] = 0;
    queue<int> q;
    q.push(T);
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j ^ 1].c && dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
    return dis[S] < V;
}

int dfs(int u, int flow) {
    if (u == T) {
        return flow;
    }
    int flow_now = 0;
    for (int &j = ecur[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (e[j].c && dis[u] == dis[v] + 1) {
            int f = dfs(v, min(flow - flow_now, e[j].c));
            flow_now += f;
            e[j].c -= f;
            e[j ^ 1].c += f;
            if (flow_now == flow) {
                break;
            }
        }
    }
    return flow_now;
}

int main() {
    scanf("%d%d%d", &N, &M, &K);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d", &sh[i].h, &sh[i].r);
        for (int j = 0; j < sh[i].r; j ++) {    //下标从0开始，方便tim取模
            scanf("%d", &sh[i].s[j]);
        }
    }
    #define id(i, t) ((t) * N + (i) + 2)
    S = 1;
    T = 2;
    V = N + 2;      //当前节点数
    E = 2;
    for (int tim = 1; tim <= (N + 2) * (K + 1); tim ++) {
        // printf("tim=%d,V=%d,E=%d\n", tim, V, E);
        V += N;
        bool run_dinic = false;     //如果tim这一轮没有新增到汇点的边，则不跑dinic
        for (int i = 1; i <= N; i ++) { //在站里等一秒
            add_edge(id(i, tim - 1), id(i, tim), INF32);
        }
        for (int i = 1; i <= M; i ++) { //坐船一秒
            int u = sh[i].s[(tim - 1) % sh[i].r];   //上一秒在哪儿
            int v = sh[i].s[tim % sh[i].r];         //这一秒在哪儿
            if (u == -1 || v == 0) {                //无效的坐船
                continue;
            }
            u = u == 0 ? S : id(u, tim - 1);
            v = v == -1 ? T : id(v, tim);           //网络流的节点编号，加边
            add_edge(u, v, sh[i].h);
            run_dinic |= (v == T);
        }
        if (run_dinic) {
            while (max_flow < K && bfs()) {     //dinic
                max_flow += dfs(S, INF32);
            }
            if (max_flow >= K) {
                printf("%d\n", tim);
                return 0;
            }
        }
    }
    printf("0\n");
    return 0;
}