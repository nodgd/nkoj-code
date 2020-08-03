#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_M = 5000 + 5;
const int INF32 = 1e9;

int N, M, ans;
int elast[MAX_N];
struct Edge {
    int x, y, z, next;
} e[MAX_M];
int d[2][MAX_N], vis[MAX_N];

void spfa(int dis[]) {
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF32;
    }
    dis[1] = 0;
    queue<int> q;
    q.push(1);
    vis[1] = 1;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        vis[u] = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z;
                if (!vis[v]) {
                    vis[v] = 1;
                    q.push(v);
                }
            }
        }
    }
}
void dijkstra(int dis[]) {
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF32;
    }
    dis[1] = 0;
    for (int i = 1; i <= N; i ++) {
        int u = 0, tmp = INF32;
        for (int j = 1; j <= N; j ++) {
            if (!vis[j] && tmp > dis[j]) {
                tmp = dis[j];
                u = j;
            }
        }
        vis[u] = 1;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (!vis[v] && dis[v] > dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z;
            }
        }
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].z);
        e[i].next = elast[e[i].x];
        elast[e[i].x] = i;
    }
    spfa(d[0]);
    dijkstra(d[1]);
    for (int i = 1; i <= N; i ++) {
        ans += d[0][i] != d[1][i];
    }
    printf("%d\n", ans);
    return 0;
}