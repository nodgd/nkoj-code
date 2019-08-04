#include <cstdio>

using namespace std;

const int MAX_N = 5000 + 5;

int f[MAX_N][MAX_N];

int main() {
    int n;
    scanf("%d", &n);
    f[1][1] = 1;
    for (int i = 2; i <= n; i ++) {
        for (int j = 1; j <= i; j ++) {
            f[i][j] = f[i - 1][j - 1] + j * f[i - 1][j];
        }
    }
    int ans = 0;
    for (int j = 1; j <= n; j ++) {
        ans += f[n][j];
    }
    printf("%d\n", ans);
    return 0;
}