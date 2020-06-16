#include <bits/stdc++.h>

using namespace std;

int N, M, ans;
char m[305][305];
int vis_, vis[305], lin[305];

int hungary(int u) {
    for (int v = 1; v <= M; v ++) {
        if (vis[v] != vis_ && m[u][v]) {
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
    for (int i = 1; i <= N; i ++) {
        for (int j; scanf("%d", &j) && j; m[i][j] = 1);
    }
    for (vis_ = 1; vis_ <= N; vis_ ++) {
        ans += hungary(vis_);
    }
    printf("%d\n", ans);
    return 0;
}