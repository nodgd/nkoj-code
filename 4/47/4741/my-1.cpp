#include <bits/stdc++.h>

using namespace std;

const int MAX_K = 50 + 5;
const int MAX_LEN = 10000 + 5;
const int P = 1000000007;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

char N[MAX_LEN];
int K;
struct Matrix {
    int x[MAX_K][MAX_K];
    Matrix(int v = 0) {
        clear(v);
    }
    void clear(int v = 0) {
        for (int i = 1; i <= K; i ++) {
            for (int j = 1; j <= K; j ++) {
                x[i][j] = 0;
            }
            x[i][i] = v;
        }
    }
    void read() {
        for (int i = 1; i <= K; i ++) {
            for (int j = 1; j <= K; j ++) {
                scanf("%d", &x[i][j]);
            }
        }
    }
    void print() const {
        for (int i = 1; i <= K; i ++) {
            for (int j = 1; j <= K; j ++) {
                printf("%d%c", x[i][j], j < K ? ' ' : '\n');
            }
        }
    }
    void operator *= (const Matrix &b) {
        static long long y[MAX_K][MAX_K];
        for (int i = 1; i <= K; i ++) {
            for (int k = 1; k <= K; k ++) {
                for (int j = 1; j <= K; j ++) {
                    y[i][j] = (y[i][j] + 1ll * x[i][k] * b.x[k][j]) % P;
                }
            }
        }
        for (int i = 1; i <= K; i ++) {
            for (int j = 1; j <= K; j ++) {
                x[i][j] = y[i][j], y[i][j] = 0;
            }
        }
    }
    void operator += (const Matrix &b) {
        for (int i = 1; i <= K; i ++) {
            for (int j = 1; j <= K; j ++) {
                x[i][j] += b.x[i][j], x[i][j] -= x[i][j] >= P ? P : 0;
            }
        }
    }
    int det() {
        int res = 1;
        for (int i = 1, k; i <= K; i ++) {
            for (k = i; !x[i][k]; k ++);
            if (k > K) return 0;
            if (k != i) {
                for (int j = K; j >= i; j --) {
                    swap(x[i][j], x[k][j]);
                }
            }
            res = 1ll * res * x[i][i] % P;
            k = power_mod(x[i][i], P - 2);
            for (int j = K; j >= i; j --) {
                x[i][j] = 1ll * x[i][j] * k % P;
            }
            for (k = i + 1; k <= K; k ++) {
                if (x[k][i]) {
                    int t = P - x[k][i];
                    for (int j = K; j >= i; j --) {
                        x[k][j] = (x[k][j] + 1ll * x[i][j] * t) % P;
                    }
                }
            }
        }
        return res;
    }
};
struct Poly {
    int n, a[MAX_K << 1];
    Poly() {
        clear();
    }
    void clear() {
        n = 0;
        for (int i = 0; i <= K; i ++) {
            a[i] = 0;
        }
    }
    void lagrange(int ny, const int y[]) {
        static int b[MAX_K], c[MAX_K];
        n = ny;
        b[0] = 1;
        for (int i = 0; i <= n; i ++) {
            for (int j = i; j >= 0; j --) {
                b[j + 1] = (1ll * b[j + 1] * (P - i) + b[j]) % P;
            }
            b[0] = 1ll * b[0] * (P - i) % P;
        }
        for (int i = 0; i <= n; i ++) {
            for (int j = n; j >= 0; j --) {
                c[j] = (b[j + 1] + 1ll * c[j + 1] * i) % P;
            }
            int t = 0;
            for (int j = n; j >= 0; j --) {
                t = (1ll * t * i + c[j]) % P;
            }
            t = 1ll * y[i] * ::power_mod(t, P - 2) % P;
            for (int j = 0; j <= n; j ++) {
                a[j] = (a[j] + 1ll * t * c[j]) % P;
            }
        }
    }
    void operator *= (const Poly &b) {
        static int c[MAX_K << 1];
        for (int i = 0; i <= n; i ++) {
            for (int j = 0; j <= b.n; j ++) {
                c[i + j] = (c[i + j] + 1ll * a[i] * b.a[j]) % P;
            }
        }
        n += b.n;
        for (int i = 0; i <= n; i ++) {
            a[i] = c[i], c[i] = 0;
        }
    }
    void operator %= (const Poly &b) {
        int x = ::power_mod(b.a[b.n], P - 2);
        for (int i = n - b.n; i >= 0; i --) {
            int t = P - 1ll * a[i + b.n] * x % P;
            for (int j = 0; j <= b.n; j ++) {
                a[i + j] = (a[i + j] + 1ll * t * b.a[j]) % P;
            }
        }
        for (; n && !a[n]; n --);
    }
    void power_mod(const char b[], const Poly p) {
        Poly c;
        c.a[c.n = 0] = 1;
        *this %= p;
        for (int i = strlen(b) - 1; i >= 0; i --) {
            if (b[i] == '1') {
                c *= *this, c %= p;
            }
            *this *= *this, *this %= p;
        }
        *this = c;
    }
};

Matrix a, b;
Poly f, g;

int main() {
    static int y[MAX_K];
    scanf("%s%d", N, &K);
    a.read();
    for (int k = 0; k <= K; k ++) {
        b = a;
        b += Matrix(-k);
        y[k] = b.det();
    }
    f.lagrange(K, y);
    g.a[g.n = 1] = 1;
    g.power_mod(N, f);
    b.clear(0);
    for (int i = g.n; i >= 0; i --) {
        b *= a, b += Matrix(g.a[i]);
    }
    b.print();
    return 0;    
}