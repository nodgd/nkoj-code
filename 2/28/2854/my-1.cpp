#include <bits/stdc++.h>

using namespace std;

const int P = 8999999, Phi = 8994000;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
inline int gcd(int a, int b) {
    for (int t; b; t = a, a = b, b = t % a);
    return a;
}

int main() {
    int N, M, K, ans = 0;
    scanf("%d%d%d", &N, &M, &K);
    if (M == 0) {
        ans = power_mod(K, N) % P;
        ans = (ans + power_mod(K, N + 1 >> 1)) % P;
        ans = 1ll * ans * power_mod(2, Phi - 1) % P;
    } else if (N == 1 && M == 4) {
        ans = power_mod(K, 12);
        ans = (ans + 6ll * power_mod(K, 3)) % P;
        ans = (ans + 3ll * power_mod(K, 6)) % P;
        ans = (ans + 6ll * power_mod(K, 7)) % P;
        ans = (ans + 8ll * power_mod(K, 4)) % P;
        ans = 1ll * ans * power_mod(24, Phi - 1) % P;
    } else {
        for (int x = 0; x < M; x ++) {
            int t = gcd(x, M);
            ans = (ans + power_mod(K, t * (N << 1 | 1))) % P;
        }
        if (M & 1) {
            ans = (ans + 1ll * power_mod(K, N * M + (M + 1 >> 1)) * M) % P;
        } else {
            ans = (ans + 1ll * power_mod(K, N * M + (M >> 1)) * (M >> 1)) % P;
            ans = (ans + 1ll * power_mod(K, N * M + (M + 2 >> 1)) * (M >> 1)) % P;
        }
        ans = 1ll * ans * power_mod(M << 1, Phi - 1) % P;
    }
    printf("%d\n", ans);
    return 0;
}