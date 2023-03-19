#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500 + 5;
const int MAX_M = 5000 + 5;
const int INF32 = 1e9;

int N, M, K;
struct Edge {
    int x, y, z;
} e[MAX_M];
int dis[MAX_N][MAX_N];

void umin(int &a, int b) {
    a = a > b ? b : a;
}

int main() {
    scanf("%d%d%d", &N, &M, &K);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].z);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            dis[i][j] = INF32;
        }
        dis[i][i] = 0;
    }
    if (K <= 1) {
        for (int i = 1; i <= M; i ++) {
            dis[e[i].x][e[i].y] = e[i].z;
            dis[e[i].y][e[i].x] = e[i].z;
        }
        int ans = INF32;
        for (int k = 1; k <= N; k ++) {
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= N; j ++) {
                    if (i != j && i < k && j < k) {
                        int tmp;
                        umin(ans, tmp = dis[i][j] + dis[i][k] + dis[k][j]);
                        printf("k=%d, i=%d, j=%d, ans=%d, tmp=%d\n", k, i, j, ans, tmp);
                    }
                }
            }
            for (int i = 1; i <= N; i ++) {
                for (int j = 1; j <= N; j ++) {
                    umin(dis[i][j], dis[i][k] + dis[k][j]);
                }
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}