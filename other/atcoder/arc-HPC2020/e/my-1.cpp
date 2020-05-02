#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 10 | 5;

char a[MAX_N][MAX_N];

void solve(int x, int y, int k) {
    int m = 1 << k - 1;
    a[x + m][y + m] = 1;
    if (k > 1) {
        solve(x, y, k - 1);
        solve(x, y + m, k - 1);
        solve(x + m, y, k - 1);
        solve(x + m, y + m, k - 1);
    }
}

int main() {
    int n, m, k;
    scanf("%d%d", &n, &m);
    solve(0, 0, max(n, m));
    for (int i = 1; i < 1 << n; i ++) {
        for (int j = 1; j < 1 << m; j ++) {
            printf("%d", (int) a[i][j]);
        }
        printf("\n");
    }
    return 0;
}