#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_Q = 500 + 5;
const int MAX_N = 1 << 20;
const int P = 998244353;
const int g = 3;

int Q, ql[MAX_Q], qr[MAX_Q];
int N, f[MAX_N], nttw[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    while (b) {
        if (b & 1) {
            c = 1ll * c * a % P;
        }
        a = 1ll * a * a % P;
        b >>= 1;
    }
    return c;
}

void ntt(int a[], int n, int ty) {
    for (int i = 0; i < n; i ++) {
        int j = 0;
        for (int k = i, m = 1; m < n; m <<= 1, k >>= 1) {
            j = j << 1 | k & 1;
        }
        if (i < j) {
            swap(a[i], a[j]);
        }
    }
    nttw[0] = 1;
    for (int m = 1; m < n; m <<= 1) {
        int w = power_mod(g, P - 1 + ty * (P - 1 >> 1) / m);
        for (int i = 1; i < m; i ++) {
            nttw[i] = 1ll * nttw[i - 1] * w % P;
        }
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                register int t0 = a[i];
                register int t1 = 1ll * a[i + m] * nttw[i - k] % P;
                a[i] = t0 + t1 - (t0 + t1 >= P ? P : 0);
                a[i + m] = t0 - t1 + (t0 - t1 < 0 ? P : 0);
            }
        }
    }
    if (ty == -1) {
        int t = power_mod(n, P - 2);
        for (int i = 0; i < n; i ++) {
            a[i] = 1ll * a[i] * t % P;
        }
    }
}

int main() {
    scanf("%d", &Q);
    for (int i = 1; i <= Q; i ++) {
        scanf("%d%d", &ql[i], &qr[i]);
        N = N < qr[i] ? qr[i] : N;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = i; j <= N; j += i) {
            f[j] ++;
        }
    }
    int N_ = 1;
    for (; N_ <= N << 1; N_ <<= 1);
    ntt(f, N_, 1);
    for (int i = 0; i <= N_; i ++) {
        f[i] = 1ll * f[i] * f[i] % P;
    }
    ntt(f, N_, -1);
    for (int i = 1; i <= 100; i ++) {
        printf("f[%d]=%d\n", i, f[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        int k = 0;
        for (int j = ql[i]; j <= qr[i]; j ++) {
            k = f[k] < f[j] ? j : k;
        }
        printf("%d %d\n", k, f[k]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}