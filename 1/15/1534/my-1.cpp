#include <bits/stdc++.h>

using namespace std;

int m, n[4], f[4][100];

int main() {
    scanf("%d%d%d", &n[1], &n[2], &n[3]);
    m = n[1] + n[2] + n[3];
    f[0][0] = 1;
    for (int i = 1; i <= 3; i ++) {
        for (int j = m; j >= 1; j --) {
            for (int k = 1; k <= n[i] && k <= j; k ++) {
                f[i][j] += f[i - 1][j - k];
            }
        }
    }
    int k = 0;
    for (int i = 1; i <= m; i ++) {
        k = f[3][k] < f[3][i] ? i : k;
    }
    printf("%d\n", k);
    return 0;
}