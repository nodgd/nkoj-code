#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_M = 20000 + 5;

int N, M, K;
int a[MAX_N], b[MAX_N];
char f[MAX_M];

void dp() {
    for (int j = 0; j <= M; j ++) f[j] = 0;
    f[0] = 1;
    for (int i = 1; i <= N; i ++) if (b[i])
    for (int j = a[i]; j <= M; j ++) f[j] |= f[j - a[i]];
    if (!f[M]) return;
    printf("%d ", K);
    for (int i = 1; i <= N; i ++) if (b[i]) printf("%d ", a[i]);
    exit(0);
}
void dfs(int i, int k) {
    if (i > N || k == K) return dp();
    if (k < K) b[i] = 1, dfs(i + 1, k + 1), b[i] = 0;
    dfs(i + 1, k);
}

int main() {
    scanf("%d%d", &M, &N);
    for (int i = 1; i <= N; i ++) scanf("%d", &a[i]);
    sort(a + 1, a + 1 + N);
    for (K = 1; K <= N; K ++) dfs(1, 0);
    return 0;
}