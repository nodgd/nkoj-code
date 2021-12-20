#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;
const int INF32 = 1e9;

int N, C, ans;
int px[MAX_N], py[MAX_N];
int dis[MAX_N], vis[MAX_N];

int main() {
    scanf("%d%d", &N, &C);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &px[i], &py[i]);
        dis[i] = INF32;
    }
    dis[1] = 0;
    for (int i = 1; i <= N; i ++) {
        int k = 0, t = INF32;
        for (int j = 1; j <= N; j ++) {
            if (!vis[j] && t > dis[j]) {
                t = dis[j], k = j;
            }
        }
        if (!k) {
            printf("-1\n");
            return 0;
        }
        ans += dis[k];
        vis[k] = 1;
        for (int j = 1, d; j <= N; j ++) {
            if (!vis[j] && dis[j] > (d = (px[k] - px[j]) * (px[k] - px[j]) + (py[k] - py[j]) * (py[k] - py[j])) && d >= C) {
                dis[j] = d;
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}