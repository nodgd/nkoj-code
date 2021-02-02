#include <bits/stdc++.h>

using namespace std;

const int P = 998244353;

typedef long long i64;

i64 N, M, f[1 << 20 | 5];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
void fwt(i64 a[], int n, int ty) {
    for (int m = 1; m < n; m <<= 1) {
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                i64 t0 = a[i], t1 = a[i + m];
                a[i] = t0 + t1, a[i + m] = t0 - t1;
            }
        }
    }
    for (int i = 0; i < n; i ++) {
        a[i] = (a[i] + 1ll * P * P) % P;
    }
    if (ty == 1) return;
    int t = power_mod(n, P - 2);
    for (int i = 0; i < n; i ++) {
        a[i] = a[i] * t % P;
    }
}

int main() {
    scanf("%lld%lld", &N, &M);
    int n;
    for (n = 1; n <= M; n <<= 1);
    for (int i = 1, j; i <= M; i ++) {
        f[j = i & i - 1 ? j + 1 : 1] ++;
    }
    fwt(f, n, 1);
    N %= P - 1;
    for (int i = 0; i < n; i ++) {
        f[i] = power_mod(f[i], N);
    }
    fwt(f, n, -1);
    N = 0;
    for (int i = 1; i < n; i ++) {
        N += f[i];
    }
    printf("%lld\n", N % P);
    return 0;
}