#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 5;
const int MAX_V = 300 + 10;
const int MAX_E = 20000 + 5;
const int INF32 = 999999999;

int N, K, S, T, E, ans;
char lik[MAX_N][MAX_N];
int elast[MAX_V], ecur[MAX_V], dis[MAX_V], gap[MAX_V];
struct Edge {
    int y, c, next;
} e[MAX_E];

void add_edge(int u, int v, int c) {
    e[E].y = v;
    e[E].c = c;
    e[E].next = elast[u];
    elast[u] = E ++;
    e[E].y = u;
    e[E].c = 0;
    e[E].next = elast[v];
    elast[v] = E ++;
}

void bfs() {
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
            if (flow_now == flow || dis[S] == T) {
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

bool check(int R) {
    E = 2;
    for (int i = 1; i <= N; i ++) {
        add_edge(S        , i + N * 0, R);
        add_edge(i + N * 0, i + N * 1, R);
        add_edge(i + N * 0, i + N * 2, K);
        add_edge(i + N * 3, T        , R);
        add_edge(i + N * 4, i + N * 3, R);
        add_edge(i + N * 5, i + N * 3, K);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (lik[i][j] == 'Y') {
                add_edge(i + N * 1, j + N * 4, 1);
            } else {
                add_edge(i + N * 2, j + N * 5, 1);
            }
        }
    }
    // for (int j = 2; j < E; j += 2) {
    //     printf("%d %d %d\n", e[j ^ 1].y, e[j].y, e[j].c);
    // }
    int flow = 0;
    for (bfs(); dis[S] < T; flow += isap(S, INF32));
    for (int i = 0; i <= T; i ++) {
        elast[i] = 0;
        gap[i] = 0;
    }
    // printf("R=%d,flow=%d\n", R, flow);
    return flow == R * N;
}

int main() {
    scanf("%d%d", &N, &K);
    S = N * 6 + 1;
    T = S + 1;
    E = 2;
    for (int i = 1; i <= N; i ++) {
        scanf("%s", lik[i] + 1);
    }
    for (int R = 1; ; R ++) {
        if (!check(R)) {
            printf("%d\n", R - 1);
            break;
        }
    }
    return 0;
}