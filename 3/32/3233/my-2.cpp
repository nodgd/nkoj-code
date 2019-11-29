#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 12 | 5;
const int P = 998244353;

int N, a[MAX_N];
int fac[MAX_N], inv[MAX_N], invfac[MAX_N];
int F[MAX_N], f[MAX_N], ans;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    fprintf(stderr, "clock=%d\n", clock());
    F[N] = 1;
    for (int i = N - 1; i >= 0; i --) {
        F[i] = (1ll * (F[i + 1] + 1) * (F[i + 1] + 1) - 1) % P;
    }
    fac[0] = 1;
    for (int i = 1; i <= N; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    inv[1] = 1;
    for (int i = 2; i <= N; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    invfac[0] = 1;
    for (int i = 1; i <= N; i ++) {
        invfac[i] = 1ll * invfac[i - 1] * inv[i] % P;
    }
    fprintf(stderr, "clock=%d\n", clock());
    for (int i = N; i >= 0; i --) {
        int tf = 0;
        for (int j = i + 1; j <= N; j ++) {
            tf = (tf + 1ll * f[j] * invfac[j - i] % P * invfac[N - j]) % P;
        }
        f[i] = (F[i] - 1ll * tf * fac[N - i]) % P + P;
    }
    for (int j = 1; j <= N; j ++) {
        long long tmp = 0;
        for (int i = j; i <= N; i ++) {
            tmp += a[i] * fac[i] % P * invfac[i - j] % P;
        }
        ans = (ans + 1ll * j * invfac[j - 1] % P * f[j] % P * tmp) % P;
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
