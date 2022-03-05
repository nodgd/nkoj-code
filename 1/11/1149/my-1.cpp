#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;

char a[MAX_N], b[MAX_N];
int K, na, nb, f[MAX_N][MAX_N];

int main() {
    scanf("%s%s", a + 1, b + 1);
    na = strlen(a + 1);
    nb = strlen(b + 1);
    scanf("%d", &K);
    for (int i = 1; i <= na; i ++) {
        f[i][0] = K * i;
    }
    for (int j = 1; j <= nb; j ++) {
        f[0][j] = K * j;
    }
    for (int i = 1; i <= na; i ++) {
        for (int j = 1; j <= nb; j ++) {
            f[i][j] = f[i - 1][j - 1] + abs(a[i] - b[j]);
            f[i][j] = min(f[i][j], f[i - 1][j] + K);
            f[i][j] = min(f[i][j], f[i][j - 1] + K);
        }
    }
    printf("%d\n", f[na][nb]);
    return 0;
}