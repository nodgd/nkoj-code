#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 1000 + 5;

int N, M;
int px[MAX_N], py[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
i64 dis[MAX_N];
double ans;

inline i64 get_dis(int i, int j) {
    return 1ll * (px[i] - px[j]) * (px[i] - px[j]) + 1ll * (py[i] - py[j]) * (py[i] - py[j]);
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &px[i], &py[i]);
    }
    for (int i = 1, j = 1; i <= M; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        dis[i] = 1e15;
    }
    priority_queue<pair<i64,int>> pq;
    pq.push(make_pair(0ll, 1));
    dis[1] = 0;
    while (pq.size()) {
        int u = pq.top().second;
        i64 d = -pq.top().first;
        pq.pop();
        if (dis[u] != d) continue;
        ans += sqrt(dis[u]);
        dis[u] = -1;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (dis[v] > 0) {
                dis[v] = 0;
                pq.push(make_pair(-dis[v], v));
            }
        }
        for (int v = 1; v <= N; v ++) {
            i64 d = get_dis(u, v);
            if (dis[v] > d) {
                dis[v] = d;
                pq.push(make_pair(-d, v));
            }
        }
    }
    printf("%.2lf\n", ans);
    return 0;
}