#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 150 + 5;

int N, M;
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
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        int a, b;
        scanf("%d%d", &a, &b);
        e[a][b] = 1;
    }
    for (int i = 1; i <= N; i ++) {
        vis_ ++;
        ans += hungary(i);
    }
    printf("%d\n", N - ans);
    return 0;
}