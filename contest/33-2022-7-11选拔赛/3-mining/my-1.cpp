#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;
const int MAX_M = 20000 + 5;
const int MAX_P = 100000 + 5;
const int INF32 = 1e9;

int T, N, M;
struct Edge {
    int x, y, z;
    int k, pl, pr;
} e[MAX_M];
int p[MAX_P];
int ans, d[MAX_N], dis[MAX_N][MAX_N];

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                dis[i][j] = INF32;
            }
            dis[i][i] = 0;
            d[i] = INF32;
        }
        ans = 0;
        for (int i = 1; i <= M; i ++) {
            scanf("%d%d%d%d", &e[i].x, &e[i].y, &e[i].z, &e[i].k);
            if (e[i].k) {
                for (int j = 1; j <= e[i].k; j ++) {
                    scanf("%d", &p[j]);
                }
                sort(p + 1, p + 1 + e[i].k);
                for (int j = 1; j < e[i].k; j ++) {
                    ans = max(ans, p[j + 1] - p[j]);
                }
                d[e[i].x] = min(d[e[i].x], e[i].pl = p[1]);
                d[e[i].y] = min(d[e[i].y], e[i].pr = e[i].z - p[e[i].k]);
            } else {
                dis[e[i].x][e[i].y] = e[i].z;
                dis[e[i].y][e[i].x] = e[i].z;
            }
        }
        for (int k = 1; k <= N; k ++) {
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= N; j ++) {
                    if (dis[i][j] > dis[i][k] + dis[k][j]) {
                        dis[i][j] = dis[i][k] + dis[k][j];
                    }
                }
            }
        }
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                d[i] = min(d[i], d[j] + dis[i][j]);
            }
        }
        for (int i = 1; i <= M; i ++) {
            if (e[i].k) {
                ans = max(ans, d[e[i].x] + e[i].pl);
                ans = max(ans, d[e[i].y] + e[i].pr);
            } else {
                ans = max(ans, d[e[i].x] + d[e[i].y] + e[i].z);
            }
        }
        printf("%.1lf\n", ans * 0.5);
    }
    return 0;
}