//O(n^3)
#include <cstdio>
#include <cstring>

int a[505], b[505], f[505][505];
int main() {
    int n;
    scanf("%d", &n);
    while (n --) {
        int A,B;
        scanf("%d", &A);
        for (int i = 1; i <= A; i ++) {
            scanf("%d", &a[i]);
        }
        scanf("%d", &B);
        for (int j = 1; j <= B; j ++) {
            scanf("%d", &b[j]);
        }
        int ans = 0;
        for (int i = 1; i <= A; i ++) {
            for (int j = 1; j <= B; j ++) {
                f[i][j] = f[i - 1][j];
                if (a[i] == b[j]) {
                    f[i][j] = f[i][j] < 1 ? 1 : f[i][j];
                    for (int k = 1; k < j; k ++) {
                        if (b[k] < b[j] && f[i][j] < f[i - 1][k] + 1) {
                            f[i][j] = f[i - 1][k] + 1;
                        }
                    }
                }
                ans = ans < f[i][j] ? f[i][j] : ans;
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}