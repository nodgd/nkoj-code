#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;
const int P = 100000000;

int N, M;
char a[MAX_N], b[MAX_N];
int f[MAX_N][MAX_N], g[MAX_N][MAX_N];

int main() {
    scanf("%s%s", a + 1, b + 1);
    N = strlen(a + 1);
    M = strlen(b + 1);

    //初值：只要一个字符串为空，则公共子序列 长度=0 方案数=1
    for (int i = 0; i <= N; i ++) g[i][0] = 1;
    for (int j = 0; j <= M; j ++) g[0][j] = 1;

    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            //先把f[i][j]算出来
            if (a[i] == b[j]) f[i][j] = f[i - 1][j - 1] + 1;
            else f[i][j] = max(f[i - 1][j], f[i][j - 1]);
            //开始算方案数
            if (f[i][j] == f[i][j - 1]) g[i][j] += g[i][j - 1];
            if (f[i][j] == f[i - 1][j]) g[i][j] += g[i - 1][j];
            if (f[i][j] == f[i - 1][j - 1]) g[i][j] -= g[i - 1][j - 1];
            if (a[i] == b[j]) g[i][j] += g[i - 1][j - 1];
            //g[i][j] = x+y-z  或者  x+y+z   可能是负数，所以取模时保证非负
            g[i][j] = (g[i][j] + P) % P;
        }
    }
    printf("%d\n%d\n", f[N][M] - 1, g[N][M]);
    return 0;
}