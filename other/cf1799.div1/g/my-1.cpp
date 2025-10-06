#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;
const int P = 998244353;

int n, vc[MAX_N], vt[MAX_N], wt[MAX_N];
int N, a[MAX_N], b[MAX_N], sa[MAX_N], sb[MAX_N];
int c[MAX_N][MAX_N], f[MAX_N][MAX_N];

int main() {
    scanf("%d", &n);
    for (int i = 0; i <= n; i ++) {
        c[i][0] = 1;
        for (int j = 1; j <= i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            c[i][j] -= c[i][j] >= P ? P : 0;
        }
    }
    for (int i = 1; i <= n; i ++) {
        scanf("%d", &vc[i]);
    }
    for (int i = 1; i <= n; i ++) {
        scanf("%d", &vt[i]);
        wt[i] = vt[i];
    }
    sort(wt + 1, wt + 1 + n);
    N = unique(wt + 1, wt + 1 + n) - wt - 1;
    for (int i = 1; i <= n; i ++) {
        int j = lower_bound(wt + 1, wt + 1 + N, vt[i]) - wt;
        b[j] ++, a[j] += vc[i];
    }
    printf("N=%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("i=%d, a=%d,b=%d\n", i, a[i], b[i]);
        sa[i] = sa[i - 1] + a[i];
        sb[i] = sb[i - 1] + b[i];
    }
    f[0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j <= sb[i - 1]; j ++) {
            if (f[i - 1][j] == 0) continue;
            printf("f[%d][%d]=%d\n", i - 1, j, f[i - 1][j]);
            int k = sa[i - 1] - sb[i - 1] + j;
            if (k < 0 || k > sa[i - 1]) continue;
            for (int x = 0; x <= a[i] && x <= j; x ++) {
                for (int y = 0; y <= b[i] && y <= k; y ++) {
                    int jj = j - x + b[i] - y;
                    int kk = k - y + a[i] - x;
                    long long t = f[i - 1][j];
                    t = t * c[j][x] % P;
                    t = t * c[jj][j - x] % P;
                    t = t * c[k][y] % P;
                    t = t * c[kk][k - y] % P;
                    f[i][jj] = f[i][jj] + t;
                    f[i][jj] -= f[i][jj] >= P ? P : 0;
                    printf("    jj=%d,kk=%d, f[%d][%d]+=%d\n", i, jj, t);
                }
            }
        }
    }
    printf("%d\n", f[N][0]);
    return 0;
}