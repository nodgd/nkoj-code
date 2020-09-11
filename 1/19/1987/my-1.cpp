#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1605;

int n, N, ans;
char a[45][45];
char b[MAX_N][MAX_N];

void gauss_dfs(int i, int cnt) {
    if (i == 0) {
        ans = ans > cnt ? cnt : ans;
        return;
    }
    if (cnt >= ans) {
        return;
    }
    if (b[i][i] == 1) {
        if (b[i][N + 1]) {
            for (int k = i - 1; k >= 1; k --) {
                b[k][N + 1] ^= b[k][i];
            }
            gauss_dfs(i - 1, cnt + 1);
            for (int k = i - 1; k >= 1; k --) {
                b[k][N + 1] ^= b[k][i];
            }
        } else {
            gauss_dfs(i - 1, cnt);
        }
    } else if (b[i][N + 1] == 0) {
        gauss_dfs(i - 1, cnt);
        for (int k = i - 1; k >= 1; k --) {
            b[k][N + 1] ^= b[k][i];
        }
        gauss_dfs(i - 1, cnt + 1);
        for (int k = i - 1; k >= 1; k --) {
            b[k][N + 1] ^= b[k][i];
        }
    }
}
void gauss() {
    for (int i = 1, k; i <= N; i ++) {
        for (k = i; k <= N && !b[k][i]; k ++);
        if (k > N) {
            continue;
        }
        if (k != i) {
            for (int j = N + 1; j >= i; j --) {
                swap(b[i][j], b[k][j]);
            }
        }
        for (k = i + 1; k <= N; k ++) {
            if (k != i && b[k][i]) {
                for (int j = N + 1; j >= i; j --) {
                    b[k][j] ^= b[i][j];
                }
            }
        }
    }
    ans = 1e9;
    gauss_dfs(N, 0);
}

int main() {
    scanf("%d", &n);
    N = n * n;
    #define id(x, y) ((x - 1) * n + y)
    for (int i = 1; i <= n; i ++) {
        scanf("%s", a[i] + 1);
    }
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            b[id(i, j)][id(i, j)] = 1;
            if (j > 1) b[id(i, j)][id(i, j - 1)] = 1;
            if (j < n) b[id(i, j)][id(i, j + 1)] = 1;
            if (i > 1) b[id(i, j)][id(i - 1, j)] = 1;
            if (i < n) b[id(i, j)][id(i + 1, j)] = 1;
            b[id(i, j)][N + 1] = a[i][j] == 'w';
        }
    }
    gauss();
    printf(ans <= N ? "%d\n" : "inf\n", ans);
    return 0;
}