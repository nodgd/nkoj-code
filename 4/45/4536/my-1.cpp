#include <bits/stdc++.h>

using namespace std;

const int MAX_X = 50 + 5;
const int MAX_NTT = 1 << 11 | 5;
const int P = 998244353, G = 3;

inline int power_mod(int a, int b, int p = P) {
    int c = 1;
    for (a %= p; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % p : c;
        a = 1ll * a * a % p;
    }
    return c;
}
const int* ntt_get_w(int m) {
    static int w_[MAX_NTT], *wh = w_, *w[MAX_NTT];
    if (!w[m]) {
        int wm = power_mod(G, (P - 1 >> 1) / m);
        for (int i = wh[0] = 1; i < m; i ++) wh[i] = 1ll * wh[i - 1] * wm % P;
        w[m] = wh, wh += m;
    }
    return w[m];
}
void ntt(int a[], int n, int ty) {
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) swap(a[i], a[j]);
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    for (int m = 1; m < n; m <<= 1) {
        const int *w = ntt_get_w(m);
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

int N, X, M, nM;

struct State {
    int n10, f[MAX_X][MAX_NTT];
    void ntt(int ty) {
        for (int x = 0; x < X; x ++) {
            ::ntt(f[x], nM, ty);
        }
        if (ty == 1) return;
        for (int x = 0; x < X; x ++) {
            int *fx = f[x] + M + 1;
            for (; fx - f[x] < nM; fx += 4) {
                fx[0] = 0, fx[1] = 0, fx[2] = 0, fx[3] = 0;
            }
        }
    }
    void muleq(State &b) {
        static State c;
        for (int x = 0; x < X; x ++) {
            for (int y = 0; y < X; y ++) {
                int *ax = f[x], *by = b.f[y], *cz = c.f[(x * b.n10 + y) % X];
                for (; ax - f[x] < nM; ax += 4, by += 4, cz += 4) {
                    cz[0] = (cz[0] + 1ll * ax[0] * by[0]) % P;
                    cz[1] = (cz[1] + 1ll * ax[1] * by[1]) % P;
                    cz[2] = (cz[2] + 1ll * ax[2] * by[2]) % P;
                    cz[3] = (cz[3] + 1ll * ax[3] * by[3]) % P;
                }
            }
        }
        n10 = n10 * b.n10 % X;
        for (int x = 0; x < X; x ++) {
            int *ax = f[x], *cx = c.f[x];
            for (; ax - f[x] < nM; ax += 4, cx += 4) {
                ax[0] = cx[0], cx[0] = 0;
                ax[1] = cx[1], cx[1] = 0;
                ax[2] = cx[2], cx[2] = 0;
                ax[3] = cx[3], cx[3] = 0;
            }
        }
    }
};

int main() {
    static State a, c;
    scanf("%d%d%d", &N, &X, &M);
    for (nM = 1; nM <= M + M; nM <<= 1);
    if (1) {
        c.n10 = 1;
        c.f[0][0] = 1;
        a.n10 = 10 % X;
        for (int i = 0; i < 10 && i <= M; i ++) {
            a.f[i % X][i] = 1;
        }
    }
    for (; N; N >>= 1) {
        a.ntt(1);
        if (N & 1) {
            c.ntt(1);
            c.muleq(a);
            c.ntt(-1);
        }
        a.muleq(a);
        a.ntt(-1);
    }
    for (int i = 0, t = 0; i <= M; i ++) {
        t += c.f[0][i], t -= t >= P ? P : 0;
        printf("%d%c", t, i < M ? ' ' : '\n');
    }
    return 0;
}