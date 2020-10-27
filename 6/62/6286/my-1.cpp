#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;
const int P = 998244353;
const long long P2 = 1ll * P * P;

int N, K;
int c[MAX_N], pc[MAX_N], f[MAX_N], g0[MAX_N], g1[MAX_N];

int main() {
    scanf("%d%d", &N, &K);
    c[0] = pc[0] = f[0] = g0[0] = g1[0] = 1;
    for (int i = 1; i <= N; i ++) {
        pc[i] = pc[i - 1];
        for (int t = 2, j = i - 1; j; j >>= 1) {
            pc[i] = j & 1 ? 1ll * pc[i] * t % P : pc[i];
            t = 1ll * t * t % P;
        }
        f[i] = pc[i];
        for (int j = 1; j < i; j ++) {
            f[i] = (f[i] - 1ll * f[j] * c[j - 1] % P * pc[i - j] + P2) % P;
        }
        for (int j = 1; j <= i && j <= K; j ++) {
            g0[i] = (g0[i] + 1ll * f[j] * c[j - 1] % P * g0[i - j]) % P;
        }
        if (i < K) {
            g1[i] = g0[i];
        } else {
            for (int j = 1; j <= i && j < K; j ++) {
                g1[i] = (g1[i] + 1ll * f[j] * c[j - 1] % P * g1[i - j]) % P;
            }
        }
        for (int j = i; j >= 1; j --) {
            c[j] += c[j - 1], c[j] -= c[j] >= P ? P : 0;
        }
    }
    printf("%d\n", (g0[N] - g1[N] + P) % P);
    return 0;
}