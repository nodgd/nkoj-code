#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;

int N, K, c[MAX_N], color, ans;
int elast[MAX_N];
struct Edge {
    int y, z, next;
} e[MAX_N << 1];

void dfs(int u, int fa, int dis) {
    if (c[u] == color && ans > dis) {
        ans = dis;
    }
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs(v, u, dis + e[j].z);
        }
    }
}

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &c[i]);
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        e[j].y = y;
        e[j].z = z;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].z = z;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        color = (c[i] + 1) % K;
        ans = 2e9;
        dfs(i, 0, 0);
        printf("%d\n", ans);
    }
    return 0;
}