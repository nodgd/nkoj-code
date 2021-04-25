#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;
int N, K, a[MAX_N << 2];
int ey[MAX_N << 2], enext[MAX_N << 2], elast[MAX_N], vis[MAX_N << 1];

inline void add_edge(int x, int y, int j) {
    ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
    ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
}
void dfs_euler(int i) {
    for (int j = elast[i]; j; j = enext[j]) {
        if (!vis[j >> 1]) {
            vis[j >> 1] = 1;
            dfs_euler(ey[j]);
            if (++ K & 1) printf("%d %d ", j >> 1, N * 4 + 1 - (j >> 1));
        }
    }
}
int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N << 2; i ++) scanf("%d", &a[i]);
    for (int i = 1; i <= N << 1; i ++) add_edge(a[i], a[N * 4 + 1 - i], i << 1);
    for (int i = 1; i <= N; i ++) dfs_euler(i);
    return 0;
}