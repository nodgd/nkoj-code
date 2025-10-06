#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 30 + 5;
const int MAX_M = 200 + 5;
const int MAX_S = 600 + 5;
const int INF32 = 1e9;

int N, M, Z;
struct Edge {
    int x, y, z;
} e[MAX_M];
int go[MAX_N][MAX_N], vis[MAX_N];
int f[MAX_N][MAX_N][MAX_S];
double ans;

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].z);
        Z = max(Z, e[i].z);
        go[e[i].x][e[i].y] = 1;
    }

    for (int i = 1; i <= N; i ++) {
        go[i][i] = 1;
    }
    for (int k = 1; k <= N; k ++) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                go[i][j] |= go[i][k] & go[k][j];
            }
        }
    }
    if (!go[1][N]) {
        printf("-1\n");
        return 0;
    }
    for (int i = 1; i <= N; i ++) {
        if (!go[1][i] || !go[i][N]) {
            vis[i] = -1;
        }
    }

    ans = INF32;
    for (int x = 1; x <= N; x ++) {
        if (vis[x] == -1) continue;
        vector<int> ver;
        for (int i = 1; i <= N; i ++) {
            if (go[i][x] && go[x][i]) {
                ver.push_back(i);
            }
        }
        int n = ver.size();
        for (int i = 0; i <= N; i ++) {
            for (int y = 1; y <= N; y ++) {
                for (int s = 0; s <= N * Z; s ++) {
                    f[i][y][s] = INF32;
                }
            }
        }
        f[0][x][0] = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                for (int s = e[j].z; s <= i * Z; s ++) {
                    int tf = f[i - 1][e[j].x][s - e[j].z] + e[j].z * e[j].z;
                    f[i][e[j].y][s] = min(f[i][e[j].y][s], tf);
                    // if (tf < INF32) {
                    //     printf("x=%d, i=%d,e=(%d,%d,%d),s=%d, tf=%d\n", x, i, e[j].x, e[j].y, e[j].z, s, tf);
                    // }
                    if (e[j].y == x) {
                        double res = 1.0 * f[i][e[j].y][s] / i - 1.0 * s * s / (i * i);
                        ans = min(ans, res);
                    }
                }
            }
        }
        if (x != 1) continue;
        for (int i = 1; i <= N; i ++) {
            for (int s = 0; s <= i * Z; s ++) {
                double res = 1.0 * f[i][N][s] / i - 1.0 * s * s / (i * i);
                ans = min(ans, res);
            }
        }
    }
    printf("%.15lf\n", ans);
    return 0;
}