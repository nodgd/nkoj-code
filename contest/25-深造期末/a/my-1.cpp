#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;
const int MAX_NTT = 1 << 20 | 5;
const int P = 998244353, g = 3;

char is_prime[MAX_N];
int pn, prime[MAX_N / 5];

void init_prime(int n) {
    for (int i = 2; i <= n; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= n; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= n; j ++) {
            is_prime[k] = 0;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
}

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

void ntt(int a[], int n, int ty) {
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) swap(a[i], a[j]);
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    static int w[MAX_NTT];
    w[0] = 1;
    for (int m = 1; m < n; m <<= 1) {
        int wn = power_mod(g, P - 1 + ty * (P - 1) / (m << 1));
        for (int i = m - 2; i >= 0; i -= 2) {
            w[i] = w[i >> 1];
            w[i + 1] = 1ll * w[i] * wn % P;
        }
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                int t0 = a[i], t1 = 1ll * a[i + m] * w[i - k] % P;
                a[i] = t0 + t1, a[i] -= a[i] >= P ? P : 0;
                a[i + m] = t0 - t1, a[i + m] += a[i + m] < 0 ? P : 0;
            }
        }
    }
    if (ty == 1) return;
    int t = power_mod(n, P - 2);
    for (int i = 0; i < n; i ++) {
        a[i] = 1ll * a[i] * t % P;
    }
}

int main() {
    static int a[MAX_NTT], b[MAX_NTT];
    int N, n;
    scanf("%d", &N);
    init_prime(N);
    for (n = 1; n < N * 3; n <<= 1);
    for (int i = 1; i <= pn; i ++) a[prime[i]] = 1;
    ntt(a, n, 1);
    for (int i = 0; i < n; i ++) {
        b[i] = 1ll * a[i] * a[i] % P;
        a[i] = 1ll * a[i] * b[i] % P;
    }
    ntt(a, n, -1);
    ntt(b, n, -1);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", i & 1 ? a[i] : b[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}