#include <bits/stdc++.h>

using namespace std;

const int MAX_X = 24 + 5;
const int MAX_N = 576 + 5;

int N, ax[MAX_N], ay[MAX_N];
int lin[MAX_N], vis[MAX_N], vis_, ans;

int hungary(int u) {
    for (int v = u + 1; v <= N; v ++) {
        if (ax[u] <= ax[v] && ay[u] <= ay[v] && vis[v] != vis_) {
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
        ax[++ N] = x;
        ay[N] = y;
    }
    for (int i = 1; i <= N; i ++) {
        vis_ ++;
        ans += hungary(i);
    }
    printf("%d\n", N - ans);
    return 0;
}