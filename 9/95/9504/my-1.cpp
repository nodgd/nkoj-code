#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, M;
int a[MAX_N], b[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
char vis[MAX_N], ans[MAX_N];

void dfs(int u) {
    vis[u] = 1;
    for (int j = elast[u]; j; j = enext[j]) {
        if (!ans[j >> 1]) {
            ans[j >> 1] = '0' + (j & 1);
            if (!vis[ey[j]]) dfs(ey[j]);
        }
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &b[i]);
    }
    for (int i = 1, j = 2; i <= M; i ++) {
        ey[j] = b[i], enext[j] = elast[a[i]], elast[a[i]] = j ++;
        ey[j] = a[i], enext[j] = elast[b[i]], elast[b[i]] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        if (!vis[i]) dfs(i);
    }
    printf("%s\n", ans + 1);
    return 0;
}
