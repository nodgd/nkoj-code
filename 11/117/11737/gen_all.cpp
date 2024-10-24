#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11737);
int pid;
char fn[1000];

const int MAX_N = 1 << 22 | 5;
const int P = 998244353, g = 3;

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
void ntt(int a[], int n, int ty) {
    for (int i = 0, j = 0; i < n; i ++) {
        if (i < j) swap(a[i], a[j]);
        for (int k = n >> 1; (j ^= k) < k; k >>= 1);
    }
    static int w[MAX_N];
    for (int m = 1; m < n; m <<= 1) {
        int wm = power_mod(g, (P - 1) / (m << 1));
        w[0] = 1;
        for (int i = m - 2; i >= 0; i -= 2) {
            w[i] = w[i >> 1];
            w[i + 1] = 1ll * w[i] * wm % P;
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
    reverse(a + 1, a + n);
    int t = power_mod(n, P - 2);
    for (int i = 0; i < n; i ++) {
        a[i] = 1ll * a[i] * t % P;
    }
}


void gen_one(int N, int A, int Ty = 1) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fout = fopen(fn, "w");

    static int n, a[MAX_N], f[MAX_N], g[MAX_N], X;
    int b = Rand() % 50 + 5;
    for (int i = 1; i <= N; i ++) {
        do {
            a[i] = Rand() % (A - b) + 1;
        } while (Ty == 0 && (a[i] - 1) % b >= b / 3);
    }
    for (n = 1; n >> 2 <= A; n <<= 1);
    for (int i = 0; i < n; i ++) {
        f[i] = g[i] = 0;
    }
    for (int i = 1; i <= N; i ++) {
        f[a[i]] += 1;
        g[a[i] << 1] += 1;
    }
    ntt(f, n, 1);
    ntt(g, n, 1);
    for (int i = 0; i < n; i ++) {
        g[i] = 1ll * g[i] * f[i] % P;
        f[i] = 1ll * f[i] * f[i] % P * f[i] % P;
    }
    ntt(f, n, -1);
    ntt(g, n, -1);
    for (int i = 0; i < n; i ++) {
        f[i] = (f[i] + 3ll * (P - g[i])) % P;
    }
    for (int i = 1; i <= N; i ++) {
        f[a[i] * 3] -= 1;
    }
    vector<int> good;
    for (int i = A - b; i <= A; i ++) {
        if (Ty == 1 && f[i]) good.push_back(i);
        if (Ty == 0 && !f[i]) good.push_back(i);
    }
    assert(good.size());
    X = good[Rand() % good.size()];

    fprintf(fout, "%d %d\n", N, X);
    for (int i = 1; i <= N; i ++) {
        fprintf(fout, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(fout);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1000, 1000, 0);
    gen_one(1000, 1000000, 0);
    gen_one(100000, 100000, 0);
    gen_one(1000000, 1000, 0);
    gen_one(1000000, 1000000, 0);
    
    gen_one(1000, 1000);
    gen_one(1000, 1000000);
    gen_one(100000, 100000);
    gen_one(1000000, 1000);
    gen_one(1000000, 1000000);
    return 0;
}