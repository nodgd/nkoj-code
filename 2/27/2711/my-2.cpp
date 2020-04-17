#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300 + 15;
const int MAX_E = 30000 + 5;
const int INF32 = 999999999;

int N, M;
int S, T, E, fi[MAX_N], fo[MAX_N];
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
    e[E].c = 0;
    e[E].next = elast[b];
    elast[b] = E ++; 
}

void bfs() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = T;
        gap[i] = 0;
        ecur[i] = elast[i];
    }
    dis[T] = 0;
    gap[0] = 0;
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
    for (int i = 1; i <= T; i ++) {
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
            if (flow == flow_now || dis[S] == T) {
                return flow_now;
            }
        }
    }
    if (!-- gap[dis[u]]) {
        dis[S] = T;
    }
    ++ gap[++ dis[u]];
    ecur[u] = elast[u];
    return flow_now;
}

int main() {
    int Tt;
    scanf("%d", &Tt);
    while (Tt --) {
        scanf("%d%d", &N, &M);
        S = N + 1, T = N + 2, E = 2;
        for (int i = 1; i <= M; i ++) {
            int a, b, d, u;
            scanf("%d%d%d%d", &a, &b, &d, &u);
            add_edge(a, b, u - d);  //拆解的普通边
            fo[a] += d;
            fi[b] += d;
        }
        int tmp = 0;    //计算从S出发的总容量
        for (int i = 1; i <= N; i ++) { //为了流量平衡而增加的边
            if (fi[i] > fo[i]) {
                tmp += fi[i] - fo[i];
                add_edge(S, i, fi[i] - fo[i]);
            } else {
                add_edge(i, T, fo[i] - fi[i]);
            }
        }
        int flow = 0;
        for (bfs(); dis[S] < T; flow += isap(S, INF32));    //跑最大流
        if (flow == tmp) {
            printf("Yes\n"); 
        } else {
            printf("No\n");
        }
        for (int i = 1; i <= T; i ++) { //这些数组必须得清空
            elast[i] = 0;
            fi[i] = fo[i] = 0;
        }
    }
    return 0;
}