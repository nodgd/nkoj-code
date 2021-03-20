#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;
const int P = 998244353;

int N, A, B;
int p[MAX_N], q[MAX_N];
int f[MAX_N], g[MAX_N], h[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%d%d%d", &N, &A, &B);
    A = 1ll * A * power_mod(B, P - 2) % P;
    B = (P + 1 - A) % P;
    p[0] = q[0] = 1;
    for (int i = 1; i <= N; i ++) {
        p[i] = 1ll * p[i - 1] * A % P;
        q[i] = 1ll * q[i - 1] * B % P;
    }
    h[0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = i; j >= 1; j --) {
            h[j] = (1ll * h[j] * p[j] + 1ll * h[j - 1] * q[i - j]) % P;
        }
        for (int j = 1; j < i; j ++) {
            g[i] = (g[i] + 1ll * g[j] * h[j]) % P;
        }
        g[i] = (P + 1 - g[i]) % P;
        f[i] = 1ll * g[i] * (i * (i - 1) >> 1) % P;
        for (int j = 1; j < i; j ++) {
            f[i] = (f[i] + 1ll * g[j] * h[j] % P * (f[i - j] + f[j] + (j * (j - 1) >> 1) + j * (i - j))) % P;
        }
        f[i] = 1ll * f[i] * power_mod(P + 1 - g[i], P - 2) % P;

        // printf("i=%d\n", i);
        // printf("    h=");
        // for (int j = 0; j <= i; j ++) printf("%d%c", h[j], j < i ? ',' : '\n');
        // printf("    g=%d, f=%d\n", g[i], f[i]);
    }
    printf("%d\n", f[N]);
    return 0;
}