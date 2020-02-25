#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;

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
    scanf("%d%d", &M, &N);
    N -= M;
    while (true) {
        int a, b;
        scanf("%d%d", &a, &b);
        if (a == -1 || b == -1) {
            break;
        }
        e[a][b - M] = 1;
    }
    for (int i = 1; i <= M; i ++) {
        vis_ ++;
        ans += hungary(i);
    }
    printf("%d\n", ans);
    return 0;
}