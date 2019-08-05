#include <cstdio>

using namespace std;

const int MAX_N = 5000 + 5;

int F(int n, int m) {
    static int f[MAX_N][MAX_N];
    if (m == 1) {
        return 1;
    } else if (m == 0 || n < m) {
        return 0;
    } else if (f[n][m]) {
        return f[n][m];
    } else {
        return f[n][m] = F(n - 1, m - 1) + m * F(n - 1, m);
    }
}

int main() {
    int n;
    scanf("%d", &n);
    int ans = 0;
    for (int m = 1; m <= n; m ++) {
        ans += F(n, m);
    }
    printf("%d\n", ans);
    return 0;
}