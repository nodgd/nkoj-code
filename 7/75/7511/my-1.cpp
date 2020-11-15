#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300 + 5;
const int P = 1000000007;

int N, M;
int lim[MAX_N][MAX_N][2];
int f[2][MAX_N][MAX_N];

#define umin(a, b) (a = a > b ? b : a)
#define umax(a, b) (a = a < b ? b : a)
#define uadd(a, b) (a += b, a -= a >= P ? P : 0)

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1, l, r, x; i <= M; i ++) {
        scanf("%d%d%d", &l, &r, &x);
        if (lim[l][r][0] && lim[l][r][0] != x || x > r - l + 1) {
            printf("0\n");
            return 0;
        }
        lim[l][r][0] = lim[l][r][1] = x;
    }
    for (int l = N; l >= 1; l --) {
        lim[l][l][0] = lim[l][l][1] = 1;
        for (int r = l; r <= N; r ++) {
            if (!lim[l][r][0]) {
                lim[l][r][0] = 1;
                lim[l][r][1] = min(3, r - l + 1);
            }
            if (l < r) {
                umax(lim[l][r][0], lim[l + 1][r][0]);
                umax(lim[l][r][0], lim[l][r - 1][0]);
                umin(lim[l][r][1], lim[l + 1][r][1] + 1);
                umin(lim[l][r][1], lim[l][r - 1][1] + 1);
            }
        }
    }
    for (int l = 1; l <= N; l ++) {
        for (int r = N; r >= l; r --) {
            if (l > 1) {
                umax(lim[l][r][0], lim[l - 1][r][0] - 1);
                umin(lim[l][r][1], lim[l - 1][r][0]);
            }
            if (r < N) {
                umax(lim[l][r][0], lim[l][r + 1][0] - 1);
                umin(lim[l][r][1], lim[l][r + 1][1]);
            }
            // printf("l=%d, r=%d, lim=%d,%d\n", l, r, lim[l][r][0], lim[l][r][1]);
            if (lim[l][r][0] > lim[l][r][1]) {
                printf("0\n");
                return 0;
            }
        }
    }
    f[0][0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = max(0, i - 2); j >= 0; j --) {
            for (int k = max(0, j - 1); k >= 0; k --) {
                int &t = f[~i & 1][j][k];
                if (j && (2 < lim[j][i - 1][0] || lim[j][i - 1][1] < 2)) t = 0;
                if (k && (3 < lim[k][i - 1][0] || lim[k][i - 1][1] < 3)) t = 0;
                // printf("f[%d][%d][%d]=%d\n", i - 1, j, k, t);
                if (t) {
                    uadd(f[i & 1][j][k], t);
                    uadd(f[i & 1][i - 1][k], t);
                    uadd(f[i & 1][i - 1][j], t);
                }
                t = 0;
            }
        }
    }
    int ans = 0;
    for (int j = N - 1; j >= 0; j --) {
        for (int k = j ? j - 1 : 0; k >= 0; k --) {
            int &t = f[N & 1][j][k];
            if (j && (2 < lim[j][N][0] || lim[j][N][1] < 2)) t = 0;
            if (k && (3 < lim[k][N][0] || lim[k][N][1] < 3)) t = 0;
            if (!j && 1 < lim[1][N][0]) t = 0;
            if (j && !k && 2 < lim[1][N][0]) t = 0;
            printf("ans += f[%d][%d][%d]=%d\n", N, j, k, t);
            uadd(ans, t);
        }
    }
    printf("%d\n", ans);
    return 0;
}