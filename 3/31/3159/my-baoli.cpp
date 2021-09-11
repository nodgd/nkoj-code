#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 100000 + 5;
const int MAX_E = 400000 + 5;
const i64 INF64 = 1e18;

int N, M, Q;
int elast[MAX_N], ey[MAX_E], ez[MAX_E], enext[MAX_E];
i64 dis[MAX_N];

void dijkstra(int s, int t) {
    priority_queue<pair<i64,int>> pq;
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF64;
    }
    dis[s] = 0;
    pq.push(make_pair(0, s));
    while (pq.size()) {
        auto tmp = pq.top();
        pq.pop();
        int u = tmp.second;
        if (-tmp.first != dis[u]) continue;
        if (u == t) break;
        for (int j = elast[u], v; j; j = enext[j]) {
            if (dis[v = ey[j]] > dis[u] + ez[j]) {
                dis[v] = dis[u] + ez[j];
                pq.push(make_pair(-dis[v], v));
            }
        }
    }
}
int main() {
    scanf("%d%d%d", &N, &M, &Q);
    for (int i = 1, j = 2; i <= M; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        ey[j] = y, ez[j] = z, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, ez[j] = z, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int u, v; Q --;) {
        scanf("%d%d", &u, &v);
        dijkstra(u, v);
        printf("%lld\n", dis[v]);
        // break;
    }
    return 0;
}