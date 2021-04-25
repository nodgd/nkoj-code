#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_K = 200 + 5;

int N, K, K2;
int a[MAX_N], deg[MAX_N], vis[MAX_N];
int p[MAX_N][MAX_N];

int main() {
    scanf("%d%d", &N, &K);
    K2 = K + 1 >> 1;
    for (int k = 1; k <= K; k ++) {
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
        }
        for (int i = 1; i <= N; i ++) {
            register int *pai = p[a[i]];
            for (register int *aj = a + i + 1; aj - a <= N; aj ++) {
                pai[*aj] ++;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (i != j) {
                deg[i] += p[i][j] < K2;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = 0;
        for (int j = 1; j <= N; j ++) {
            if (!vis[j] && !deg[j]) {
                a[i] = j;
                vis[j] = 1;
                break;
            }
        }
        if (!a[i]) {
            printf("-1\n");
            return 0;
        }
        for (int j = 1; j <= N; j ++) {
            if (p[j][a[i]] < K2) {
                deg[j] --;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}