#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1600 + 5;

int n, m, N;
char a[MAX_N][MAX_N], x[MAX_N];
#define id(i, j) ((i - 1) * m + j)

void gauss_dfs(int i, int cnt) {
    if (i == 0) {
        if (cnt) {
            for (int i = n; i >= 1; i --) {
                for (int j = m; j >= 1; j --) {
                    printf("%c%c", x[id(i, j)], j > 1 ? ' ' : '\n');
                }
            }
            exit(0);
        }
        return;
    }
    if (a[i][i] == 0 && a[i][N + 1] == 1) {
        return;
    }
    if (a[i][N + 1] == 0) {
        x[i] = '0';
        gauss_dfs(i - 1, cnt);
    }
    if (a[i][i] == a[i][N + 1]) {
        for (int k = i - 1; k >= 1; k --) {
            a[k][N + 1] ^= a[k][i];
        }
        x[i] = '1';
        gauss_dfs(i - 1, cnt + 1);
        for (int k = i - 1; k >= 1; k --) {
            a[k][N + 1] ^= a[k][i];
        }
    }
}

int main() {
    scanf("%d%d", &n, &m);
    N = n * m;
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= m; j ++) {
            a[id(i, j)][id(i, j)] = 1;
            if (i < n) a[id(i, j)][id(i + 1, j)] = 1;
            if (i > 1) a[id(i, j)][id(i - 1, j)] = 1;
            if (j < m) a[id(i, j)][id(i, j + 1)] = 1;
            if (j > 1) a[id(i, j)][id(i, j - 1)] = 1;
        }
    }
    for (int i = 1, k; i <= N; i ++) {
        for (k = i; k <= N && !a[k][i]; k ++);
        if (k != i) {
            for (int j = N; j >= 1; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        for (k = i + 1; k <= N; k ++) {
            if (a[k][i]) {
                for (int j = N; j >= i; j --) {
                    a[k][j] ^= a[i][j];
                }
            }
        }
    }
    gauss_dfs(N, 0);
    printf("no solution.\n");
    return 0;
}