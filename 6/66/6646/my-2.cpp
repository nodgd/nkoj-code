#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_V = 200 + 15;
const int MAX_E = 30000 + 5;
const int INF32 = 999999999;

int N;
int S, T, E, Flow;
int fio[MAX_V], elast[MAX_V], ecur[MAX_V], dis[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

inline void add_edge(int a, int b, int cd, int cu) {
    fio[a] -= cd;
    fio[b] += cd;
    if (cu - cd) {
        e[E].y = b;
        e[E].c = cu - cd;
        e[E].next = elast[a];
        elast[a] = E ++;
        e[E].y = a;
        e[E].c = 0;
        e[E].next = elast[b];
        elast[b] = E ++;
    }
}

bool bfs() {
    for (int i = 1; i <= T; i ++) {
        dis[i] = T;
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
    return dis[S] < T;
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
            if (flow_now == flow_now) {
                break;
            }
        }
    }
    return flow_now;
}

int main() {
    scanf("%d", &N);
    S = 1, T = N + N, E = 2;
    add_edge(T, S, 0, INF32);
    e[3].c = INF32;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            double t;
            scanf("%lf", &t);
            if (i < N && j < N) {
                add_edge(i + 1, j + N, floor(t), ceil(t));
            } else if (j == N && i < N) {
                add_edge(S, i + 1, floor(t), ceil(t));
            } else if (i == N && j < N) {
                add_edge(j + N, T, floor(t), ceil(t));
            }
        }
    }
    S = N + N + 1, T = S + 1;
    int flow0 = 0;
    for (int i = 1; i <= N + N; i ++) {
        if (fio[i] > 0) {
            flow0 += fio[i];
            add_edge(S, i, 0, fio[i]);
        } else if (fio[i] < 0) {
            add_edge(i, T, 0, -fio[i]);
        }
    }
    for (; bfs(); Flow += dfs(S, INF32));
    if (Flow != flow0) {
        printf("No\n");
        return 0;
    }
    Flow = e[3].c - INF32;
    e[2].c = e[3].c = 0;
    for (int j = elast[S]; j; j = e[j].next) {
        e[j].c = e[j ^ 1].c = 0;
    }
    for (int j = elast[T]; j; j = e[j].next) {
        e[j].c = e[j ^ 1].c = 0;
    }
    S = 1, T = N + N;
    for (; bfs(); Flow += dfs(S, INF32));
    printf("%d\n", Flow * 3);
    return 0;
}