#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 1000000007;

int N, f[2][MAX_N], ans;

int main() {
    scanf("%d", &N);
    f[0][0] = 1;
    for (int i = 1, fac = 1, ni; (ni = i * (i + 1) >> 1) <= N; i ++) {
        int ii = i & 1;
        for (int j = 0; j < ni; j ++) {
            f[ii][j] = 0;
        }
        for (int j = ni; j <= N; j ++) {
            register int t = f[!ii][j - i] + f[ii][j - i];
            f[ii][j] = t - (t >= P ? P : 0);
        }
        fac = 1ll * fac * i % P;
        ans = (ans + 1ll * f[ii][N] * fac) % P;
    }
    ans = (ans - 1 + P) % P;
    printf("%d\n", ans);
    return 0;
}