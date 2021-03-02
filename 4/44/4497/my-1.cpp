#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int P = 1000000007;

int N, M, ans;
int a[MAX_N];
int p2[MAX_N], fac[MAX_N], ifac[MAX_N];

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
    p2[0] = fac[0] = 1;
    for (int i = 1; i <= N; i ++) {
        p2[i] = p2[i - 1] * 2 % P;
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    ifac[N] = power_mod(fac[N], P - 2);
    for (int i = N; i >= 1; i --) {
        ifac[i - 1] = 1ll * ifac[i] * i % P;
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &a[i]);
    }
    if (M == 0) {
        printf("0\n");
        return 0;
    }
    sort(a + 1, a + 1 + M);
    M = unique(a + 1, a + 1 + M) - a - 1;
    ans = 1ll * fac[N - M] * ifac[a[1] - 1] % P * ifac[N - a[M]] % P;
    for (int i = 1; i < M; i ++) {
        int k = a[i + 1] - a[i] - 1;
        if (k) {
            ans = 1ll * ans * p2[k - 1] % P * ifac[k] % P;
        }
        printf("i=%d, k=%d, ans=%d\n", i, k, ans);
    }
    printf("%d\n", ans);
    return 0;
}