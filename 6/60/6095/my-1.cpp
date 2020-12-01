#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 17 + 5;
const int MAX_2N = 1 << 17 | 5;
const int P = 998244353;

int N, M, ans;
int p[MAX_N][MAX_N], pi[MAX_N][MAX_N];
int g[MAX_2N], gi[MAX_2N], f[MAX_2N];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            p[i][j] = pi[i][j] = 1;
        }
    }
    for (int i = 1, x, y, z; i <= M; i ++) {
        scanf("%d%d%d", &x, &y, &z);
        if (-- x != -- y) {
            p[x][y] = p[y][x] = z;
            pi[x][y] = pi[y][x] = power_mod(z, P - 2);
        }
    }
    g[0] = gi[0] = 1;
    for (int s = 1, i = 0; s < 1 << N; s ++) {
        i += 1 << i + 1 <= s;
        g[s] = g[s ^ 1 << i];
        gi[s] = gi[s ^ 1 << i];
        for (int j = 0; j < i; j ++) {
            g[s] = 1ll * g[s] * (s >> j & 1 ? p[i][j] : 1) % P;
            gi[s] = 1ll * gi[s] * (s >> j & 1 ? pi[i][j] : 1) % P;
        }
    }
    for (int s = 1, i = 0; s < 1 << N; s ++) {
        i += 1 << i + 1 <= s;
        for (int t = s - 1 & s; t > s - t; t = t - 1 & s) {
            f[s] = (f[s] + 1ll * f[t] * g[s] % P * gi[t] % P * gi[s ^ t]) % P;
        }
        f[s] = 1ll - f[s], f[s] += f[s] < 0 ? P : 0;
    }
    for (int t = 1, s = (1 << N) - 1; t < 1 << N; t ++) {
        ans = (ans + 1ll * f[t] * g[s] % P * gi[t] % P * gi[s ^ t]) % P;
    }
    printf("%lld\n", ans);
    return 0;
}