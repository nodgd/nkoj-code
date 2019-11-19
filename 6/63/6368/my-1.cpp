#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500 + 5;
const int MAX_M = 125000 + 5;
const int INF32 = 999999999;

int N, M;
struct Edge {
    int x, y, z;
};
Edge e[MAX_M];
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
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].z);
        dis[e[i].x][e[i].y] = e[i].z;
        dis[e[i].y][e[i].x] = e[i].z;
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
    for (int i = 1; i <= M; i ++) {
        int dmin = INF32;
        int dmax = 0;
        for (int s = 1; s <= N; s ++) {
            int d = abs(dis[s][e[i].x] - dis[s][e[i].y]);
            dmin = dmin > d ? d : dmin;
            dmax = dmax < d ? d : dmax;
        }
        if (dmin == e[i].z) {
            printf("2\n");
        } else if (dmax < e[i].z) {
            printf("1\n");
        } else {
            printf("3\n");
        }
    }
    return 0;
}