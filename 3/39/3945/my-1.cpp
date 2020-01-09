#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int Pm = 999911659;
const int Pf = Pm - 1;
const int Pd[] = {2, 3, 4679, 35617};

int f[4][3][40000];

void init_fac() {
    for (int i = 0; i < 4; i ++) {
        int p = Pd[i];
        int* inv = f[i][0];
        int* fac = f[i][1];
        int* ifac = f[i][2];
        inv[1] = fac[0] = fac[1] = ifac[0] = ifac[1] = 1;
        for (int j = 2; j < p ; j ++) {
            inv[j] = (p - p / j) * inv[p % j] % p;
            fac[j] = fac[j - 1] * j % p;
            ifac[j] = ifac[j - 1] * inv[j] % p;
        }
    }
}

inline int power_mod(int a, int b, int p) {
    int c = 1;
    while (b) {
        if (b & 1) {
            c = 1ll * c * a % p;
        }
        a = 1ll * a * a % p;
        b >>= 1;
    }
    return c;
}

int lucas(int n, int k, int pi, int p) {
    if (n < 0 || k < 0 || n < k) {
        return 0;
    } else if (n < p) {
        return 1ll * f[pi][1][n] * f[pi][2][k] * f[pi][2][n - k] % p;
    } else {
        return 1ll * lucas(n / p, k / p, pi, p) * lucas(n % p, k % p, pi, p) % p;
    }
}

int exlucas(int n, int k) {
    i64 res = 0;
    for (int i = 0; i < 4; i ++) {
        int p = Pd[i];
        int r = lucas(n, k, i, p);
        int m = Pf / p;
        int im = power_mod(m, p - 2, p);
        res += 1ll * r * m * im;
    }
    res %= Pf;
    return res;
}

int main() {
    init_fac();
    int N, G, X = 0;
    scanf("%d%d", &N, &G);
    for (int k = 1; k * k <= N; k ++) {
        if (N % k == 0) {
            X += exlucas(N, k);
            X -= X >= Pf ? Pf : 0;
            if (k * k < N) {
                X += exlucas(N, N / k);
                X -= X >= Pf ? Pf : 0;
            }
        }
    }
    X = power_mod(G, X + Pf, Pm);
    printf("%d\n", X);
    return 0;
}