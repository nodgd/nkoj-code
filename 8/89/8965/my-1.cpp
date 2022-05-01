#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50 + 5;
const int MAX_L = 20000 + 5;
const int P = 1000000007;

int N, L, J;
int a[MAX_N];
int f[2][MAX_N][MAX_L];
int fac[MAX_L], ifac[MAX_L], ans;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%d%d", &N, &L), L --;
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    f[1][1][0] = 1, J = 0;
    for (int i = 2; i <= N; i ++) {
        int ai = a[i];
        for (int k = 1; k <= i - 1 && k <= N - i + 2; k ++) {
            auto f0 = f[i & 1][k - 1], f1 = f[i & 1][k], f2 = f[i & 1][k + 1];
            for (int j = 0; j <= J; j ++) {
                int &t = f[~i & 1][k][j];
                if (!t) continue;
                f0[j + ai + ai] = (f0[j + ai + ai] + (k - 1ll) * t) % P;
                f1[j + ai] = (f1[j + ai] + 2ll * k * t) % P;
                f2[j] = (f2[j] + (k + 1ll) * t) % P;
                t = 0;
            }
        }
        J = min(J + ai * 2, L);
    }
    int n = L + N + 1;
    fac[0] = 1;
    for (int i = 1; i <= n; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    ifac[n] = power_mod(fac[n], P - 2);
    for (int i = n; i >= 1; i --) {
        ifac[i - 1] = 1ll * ifac[i] * i % P;
    }
    for (int j = 0; j <= L; j ++) {
        int t = f[N & 1][1][j];
        int c = 1ll * fac[L - j + N] * ifac[L - j] % P * ifac[N] % P;
        ans = (ans + 1ll * t * c) % P;
    }
    printf("%d\n", ans);
    return 0;
}