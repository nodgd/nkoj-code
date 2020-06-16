#include <bits/stdc++.h>

using namespace std;

const int P = 998244353;
const int g = 3;
const int MAX_N = 1 << 18 | 5;

inline int upto2(int n) {
    int m = 1;
    while (m < n) {
        m <<= 1;
    }
    return m;
}

int read_bigint(int a[]) {
    static char s[MAX_N];
    gets(s);
    int len = strlen(s);
    for (int i = 0; i < len; i ++) {
        a[i >> 1] += (s[len - 1 - i] - '0') * (i & 1 ? 10 : 1);
    }
    return len + 1 >> 1;
}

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

const int* ntt_get_rev(int n) {
    static int rev[MAX_N];
    if (!rev[n]) {
        for (int i = 0, j = 0; i < n; i ++) {
            rev[i] = j;
            for (int k = n >> 1; (j ^= k) < k; k >>= 1);
        }
    }
    return rev;
}

const int* ntt_get_root(int m) {
    static int w_[MAX_N];
    static int* w[32];
    static int* wh = w_;
    int logm = log2(m) + 0.5;
    if (!w[logm]) {
        int w0 = power_mod(g, (P - 1 >> 1) / m);
        wh[0] = 1;
        for (int i = 1; i < m; i ++) {
            wh[i] = 1ll * wh[i - 1] * w0 % P;
        }
        w[logm] = wh;
        wh += m;
    }
    return w[logm];
}

void ntt_core(int a[], int n) {
    const int* rev = ntt_get_rev(n);
    for (int i = 0; i < n; i ++) {
        if (i < rev[i]) {
            swap(a[i], a[rev[i]]);
        }
    }
    for (int m = 1; m < n; m <<= 1) {
        const int* w = ntt_get_root(m);
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                register int t0 = a[i];
                register int t1 = 1ll * a[i + m] * w[i - k] % P;
                a[i] = t0 + t1 - (t0 + t1 >= P ? P : 0);
                a[i + m] = t0 - t1 + (t0 - t1 < 0 ? P : 0);
            }
        }
    }
}

void ntt(int a[], int n, int ty) {
    ntt_core(a, n);
    if (ty == -1) {
        reverse(a + 1, a + n);
        int inv_n = power_mod(n, P - 2);
        for (int i = 0; i < n; i ++) {
            a[i] = 1ll * a[i] * inv_n % P;
        }
    }
}

int main() {
    static int a[MAX_N], b[MAX_N];
    int na = read_bigint(a);
    int nb = read_bigint(b);
    int n = upto2(na + nb - 1);
    ntt(a, n, 1);
    ntt(b, n, 1);
    for (int i = 0; i < n; i ++) {
        a[i] = 1ll * a[i] * b[i] % P;
    }
    ntt(a, n, -1);
    for (int i = 0; i < n; i ++) {
        a[i + 1] += a[i] / 100;
        a[i] %= 100;
    }
    int sa = 0;
    for (int i = n; i >= 0; i --) {
        if ((sa += a[i]) > 0) {
            printf(sa == a[i] ? "%d" : "%02d", a[i]);
        }
    }
    if (sa == 0) {
        printf("%d\n", 0);
    }
    return 0;
}