// 暴力n^2
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50000 + 5;
const int MAX_E = 200000 + 5;
const int INF32 = 1e9;

int N, M;
int elast[MAX_N], ey[MAX_E], enext[MAX_E];
int q[MAX_N], qh, qt, dis[MAX_N], ans;

void bfs(int st) {
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF32;
    }
    qh = 0, qt = 1, q[0] = st, dis[st] = 0;
    while (qh != qt) {
        int u = q[qh ++];
        ans = max(ans, dis[u]);
        for (int j = elast[u], v; j; j = enext[j]) {
            if (dis[v = ey[j]] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                q[qt ++] = v;
            }
        }
    }
}
int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1, j = 2; i <= M; i ++) {
        int k, x, y;
        for (scanf("%d%d", &k, &x); --k; x = y) {
            scanf("%d", &y);
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (i % 1000 == 0) fprintf(stderr, "i=%d\n", i);
        bfs(i);
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}