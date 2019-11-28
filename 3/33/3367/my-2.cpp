#include <bits/stdc++.h>

using namespace std;

typedef complex<double> c64;


const int MAX_Q = 500 + 5;
const int MAX_N = 1 << 20 | 5;
const double PI = acos(-1);

int Q, ql[MAX_Q], qr[MAX_Q], N, rev[MAX_N];
c64 f[MAX_N], nttw[MAX_N];

void ntt(c64 a[], int n, int ty) {
    if (!rev[1]) {
        for (int i = 0; i < n; i ++) {
            if (!rev[i]) {
                int j = 0;
                for (int k = i, m = 1; m < n; m <<= 1, k >>= 1) {
                    j = j << 1 | k & 1;
                }
                rev[i] = j;
                rev[j] = i;
            }
        }
    }
    for (int i = 0; i < n; i ++) {
        if (i < rev[i]) {
            swap(a[i], a[rev[i]]);
        }
    }
    nttw[0] = 1;
    for (int m = 1; m < n; m <<= 1) {
        c64 w = exp(c64(0, ty * PI / m));
        for (int i = 1; i < m; i ++) {
            nttw[i] = nttw[i - 1] * w;
        }
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                c64 t0 = a[i];
                c64 t1 = a[i + m] * nttw[i - k];
                a[i] = t0 + t1;
                a[i + m] = t0 - t1;
            }
        }
    }
    if (ty == -1) {
        double tmp = 1.0 / n;
        for (int i = 0; i < n; i ++) {
            a[i] *= tmp;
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
            f[j] += 1;
        }
    }
    int N_ = 1;
    for (; N_ <= N << 1; N_ <<= 1);
    ntt(f, N_, 1);
    for (int i = 0; i <= N_; i ++) {
        f[i] *= f[i];
    }
    ntt(f, N_, -1);
    for (int i = 1; i <= Q; i ++) {
        int k = 0;
        double t = -1;
        for (int j = ql[i]; j <= qr[i]; j ++) {
            if (t < f[j].real()) {
                k = j;
                t = f[j].real();
            }
        }
        printf("%d %d\n", k, (int)(t + 0.5));
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}