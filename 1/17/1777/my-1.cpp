#include <bits/stdc++.h>

using namespace std;

int n, m, a[105][105], k;

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= m; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    scanf("%d", &k);
    k %= 360;
    if (k == 0) {
        for (int i = 1; i <= n; i ++) {
            for (int j = 1; j <= m; j ++) {
                printf("%d%c", a[i][j], j < m ? ' ' : '\n');
            }
        }
    } else if (k == 90) {
        for (int j = 1; j <= m; j ++) {
            for (int i = n; i >= 1; i --) {
                printf("%d%c", a[i][j], i > 1 ? ' ' : '\n');
            }
        }
    } else if (k == 180) {
        for (int i = n; i >= 1; i --) {
            for (int j = m; j >= 1; j --) {
                printf("%d%c", a[i][j], j > 1 ? ' ' : '\n');
            }
        }
    } else {
        for (int j = m; j >= 1; j --) {
            for (int i = 1; i <= n; i ++) {
                printf("%d%c", a[i][j], i < n ? ' ' : '\n');
            }
        }
    }
    return 0;
}