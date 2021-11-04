#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 4000 + 5;
const int MAX_M = 10000 + 5;
const int P = 998244353;

int N, M;
i64 m[MAX_M];
int f[2][MAX_N], g[MAX_N];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%lld", &m[i]);
    }
    f[1][0] = 1;
    for (int i = 2; i <= N; i ++) {
        for (int j = 0; j < i; j ++) g[j] = 0;
        for (int j = 1; j <= M; j ++) g[m[j] % i] ++;
        int *f0 = f[i & 1], *f1 = f[~i & 1];
        for (int k = 0; k < i; k ++) {
            if (!g[k]) continue;
            for (int j = 0, jj; j < i - 1; j ++) {
                jj = j + k, jj -= jj >= i ? i : 0;
                f0[jj] = (f0[jj] + 1ll * f1[j] * g[k]) % P;
            }
        }
        for (int j = 0; j < i; j ++) f1[j] = 0;
    }
    int t = power_mod(power_mod(M, N - 1), P - 2);
    for (int j = 0, *f0 = f[N & 1]; j < N; j ++) {
        f0[j] = 1ll * f0[j] * t % P;
        printf("%d\n", f0[j]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}