#include <bits/stdc++.h>

using namespace std;

typedef double f64;

const int MAX_N = 500000 + 5;
const int MAX_NTT = 1 << 20 | 5;
const int P = 7340033, g = 3;

int N, M, K, ans;
char sa[MAX_N], sb[MAX_N];
int n, fa[MAX_NTT], fb[MAX_NTT], fc[MAX_NTT];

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
        int wm = power_mod(g, (P - 1 >> 1) / m);
        for (int i = m - 2; i >= 0; i -= 2) {
            w[i + 1] = 1ll * (w[i] = w[i >> 1]) * wm % P;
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
    for (int i = 1; i < n - i; i ++) swap(a[i], a[n - i]);
    int t = power_mod(n, P - 2);
    for (int i = 0; i < n; i ++) a[i] = 1ll * a[i] * t % P;
}

int main() {
    scanf("%d%d%d%s%s", &N, &M, &K, sa, sb);
    for (n = 1; n < N + M; n <<= 1);
    for (char ch: string("ACGT")) {
        for (int i = 0, j = 0; i < N; i ++) if (sa[i] == ch) 
        for (j = max(j, i - K); j < N && j <= i + K; j ++) fa[j] = 1;
        for (int i = 0; i < M; i ++) fb[i] = sb[M - 1 - i] == ch;
        ntt(fa, n, 1), ntt(fb, n, 1);
        for (int i = 0; i < n; i ++) fc[i] = (fc[i] + 1ll * fa[i] * fb[i]) % P;
        for (int i = 0; i < n; i ++) fa[i] = 0, fb[i] = 0;
    }
    ntt(fc, n, -1);
    for (int i = 0; i <= N - M; i ++) ans += fc[M - 1 + i] == M;
    printf("%d\n", ans);
    return 0;
}