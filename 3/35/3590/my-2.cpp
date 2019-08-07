#include <cstdio>

using namespace std;

const int MAX_N = 256 + 5;

int a[MAX_N][MAX_N];
void solve(int k, int x, int y) {
    if (k == 0) {
        a[x][y] = 1;
    } else {
        int m = 1 << k - 1;
        solve(k - 1, x, y);
        solve(k - 1, x, y + m);
        solve(k - 1, x + m, y);
        solve(k - 1, x + m, y + m);
        for (int i = 0; i < m; i ++) {
            for (int j = 0; j < m; j ++) {
                a[x + i][y + j + m] += m;
                a[x + i + m][y + j] += m;
            }
        }
    }
}

int main() {
    int K;
    scanf("%d", &K);
    solve(K, 1, 1);
    int n = 1 << K;
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            printf("%d%c", a[i][j], j < n ? ' ' : '\n');
        }
    }
    return 0;
}