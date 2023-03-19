#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int INF32 = 1e9;

int N, M, m;
char s[MAX_N];
int f[MAX_N][MAX_N];
int ans1, ans2;

int main() {
    scanf("%d%d", &N, &M);
    m = M / 4;
    for (int row = 1; row <= N; row ++) {
        scanf("%s", s + 1);
        f[0][0] = 0;
        for (int i = 1; i <= M; i ++) {
            for (int j = 0; j <= i >> 1 && j <= m; j ++) {
                f[i][j] = INF32;
                if (j <= i - 1 >> 1) {
                    f[i][j] = f[i - 1][j] + (s[i] == '1');
                }
                if (i >= 2 && j >= 1) {
                    int t = s[i] == '1' || s[i - 1] == '1';
                    f[i][j] = min(f[i][j], f[i - 2][j - 1] + t);
                }
                // printf("f[%d][%d]=%d\n", i, j, f[i][j]);
            }
        }
        int res1 = f[M][m];
        f[0][0] = 0;
        for (int i = 1; i <= M; i ++) {
            for (int j = 0; j <= i >> 1 && j <= m; j ++) {
                f[i][j] = -INF32;
                if (j <= i - 1 >> 1) {
                    f[i][j] = f[i - 1][j] + (s[i] == '1');
                }
                if (i >= 2 && j >= 1) {
                    int t = s[i] == '1' || s[i - 1] == '1';
                    f[i][j] = max(f[i][j], f[i - 2][j - 1] + t);
                }
            }
        }
        int res2 = f[M][m];
        // printf("row=%d, res1=%d, res2=%d\n", row, res1, res2);
        ans1 += res1;
        ans2 += res2;
    }
    printf("%d %d\n", ans1, ans2);
    return 0;
}