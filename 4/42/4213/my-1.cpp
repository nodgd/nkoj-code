#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int INF32 = 1e9;

int N, M, Q;
int dis[MAX_N][MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            dis[i][j] = INF32;
        }
        dis[i][i] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        assert(dis[x][y] == INF32);
        dis[x][y] = z;
        dis[y][x] = z;
    }
    for (int k = 1; k <= N; k ++) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                dis[i][j] = min(dis[i][j], dis[i][k] + dis[k][j]);
            }
        }
    }
    scanf("%d", &Q);
    for (int i = 1; i <= Q; i ++) {
        int k, a, b;
        scanf("%d%d%d", &k, &a, &b);
        printf("%d\n", min(k, dis[a][b]));
    }
    return 0;
}