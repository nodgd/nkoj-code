#include <bits/stdc++.h>

using namespace std;

const int MAX_X = 24 + 5;
const int MAX_N = 576 + 5;

int X, Y, N;
int m[MAX_X][MAX_X];
char e[MAX_N][MAX_N];
int lin[MAX_N], vis[MAX_N], vis_, ans;

int hungary(int u) {
    for (int v = 1; v <= N; v ++) {
        if (e[u][v] && vis[v] != vis_) {
            vis[v] = vis_;
            if (!lin[v] || hungary(lin[v])) {
                lin[v] = u;
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    while (true) {
        int x, y;
        scanf("%d%d", &x, &y);
        if (!x && !y) {
            break;
        }
        m[x][y] = 1;
        X = X < x ? x : X;
        Y = Y < y ? y : Y;
    }
    m[1][1] = 1;
    m[X][Y] = 1;
    for (int x = 1; x <= X; x ++) {
        for (int y = 1; y <= Y; y ++) {
            if (m[x][y]) {
                m[x][y] = ++ N;
                for (int u = 1; u <= x; u ++) {
                    for (int v = 1; v <= y; v ++) {
                        if (u + v != x + y && m[u][v]) {
                            e[m[x][y]][m[u][v]] = 1;
                        }
                    }
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        vis_ ++;
        ans += hungary(i);
    }
    printf("%d\n", N - ans);
    return 0;
}