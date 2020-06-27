#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, K;
long long ans;
int elast[MAX_N];
struct Edge {
    int y, next;
    int s, t;
} e[MAX_N << 1];

void dfs(int u, int fa, int tl, int tr, long long dis) {
    // printf("u=%d, tl=%d, tr=%d, dis=%lld\n", u, tl, tr, dis);
    ans = ans < dis ? dis : ans;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa && e[j].t >= tr - K && e[j].t <= tl + K) {
            dfs(v, u, min(tl, e[j].t), max(tr, e[j].t), dis + e[j].s);
        }
    }
}

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y, s, t;
        scanf("%d%d%d%d", &x, &y, &s, &t);
        e[j].y = y;
        e[j].s = s;
        e[j].t = t;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].s = s;
        e[j].t = t;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        // printf("from i=%d\n", i);
        dfs(i, 0, 1e5, -1e5, 0);
    }
    printf("%lld\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}