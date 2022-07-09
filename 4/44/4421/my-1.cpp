#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 998244353;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

void lagrange(int n, int x[], int y[], int a[]) {
    static int b[MAX_N], c[MAX_N];
    for (int i = 0; i <= n; i ++) {
        a[i] = b[i] = c[i] = 0;
    }
    b[0] = 1;
    for (int i = 1; i <= n; i ++) {
        int xi = P - x[i];
        for (int j = i; j >= 1; j --) {
            b[j] = (b[j - 1] + 1ll * b[j] * xi) % P;
        }
        b[0] = 1ll * b[0] * xi % P;
    }
    for (int i = 1; i <= n; i ++) {
        int xi = x[i], t = 0;
        for (int j = n - 1; j >= 0; j --) {
            c[j] = (b[j + 1] + 1ll * xi * c[j + 1]) % P;
            t = (1ll * t * xi + c[j]) % P;
        }
        t = 1ll * y[i] * power_mod(t, P - 2) % P;
        for (int j = 0; j < n; j ++) {
            a[j] = (a[j] + 1ll * t * c[j]) % P;
        }
    }
}

int main() {
    static int N, xk, yk;
    static int x[MAX_N], y[MAX_N], a[MAX_N];
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &x[i], &y[i]);
    }
    lagrange(N, x, y, a);
    for (int i = 0; i < N; i ++) {
        printf("%d%c", a[i], i + 1 < N ? ' ' : '\n');
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}