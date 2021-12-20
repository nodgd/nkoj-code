#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;
const int P = 998244353;

int N;
int inv[MAX_N], f[2][MAX_N << 1];

int main() {
    scanf("%d", &N);
    inv[1] = 1;
    for (int i = 2; i <= N + N; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j <= N - i << 1; j ++) {
            f[i & 1][j] = (1ll * f[~i & 1][j + 2] * i + 1ll * f[i & 1][max(j - 1, 0)] * j + i + j) % P * inv[i + j] % P;
        }
    }
    printf("%d\n", f[N & 1][0]);
    return 0;
}