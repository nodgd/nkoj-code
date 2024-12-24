#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11834);
int pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 1 << 17 | 5;

void gen_one(int N, i64 K_, int A) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fout = fopen(fn, "w");

    static int a[MAX_N], f[MAX_N], b[MAX_N];
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % (A + 1);
        if (~pid & 1) {
            int t = 31 - __builtin_clz(A);
            a[i] >>= Rand() % t;
        }
    }

    int n;
    for (n = 1; n <= A; n <<= 1);
    for (int i = 1; i < n; i ++) f[i] = N + 1;
    f[0] = 0;
    for (int i = N; i >= 1; i --) f[a[i]] = i;
    for (int m = 1; m < n; m <<= 1) {
        for (int k = 0; k < n; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                f[i] = min(f[i], f[i + m]);
            }
        }
    }
    i64 K = 0;
    for (int i = 1; i <= N; i ++) {
        int t = 0;
        for (int j = n >> 1; j >= 1; j >>= 1) {
            if (a[i] & j) continue;
            if (f[t + j] <= i) t += j;
        }
        K += a[i] | t;
    }
    K_ = min(K_, K);
    K = Rand() % (K_ / 3) + K_ / 6;
    
    fprintf(fout, "%d %lld\n", N, K);
    for (int i = 1; i <= N; i ++) {
        fprintf(fout, "%d%c", a[i], i < N ? ' ' : '\n'); 
    }
    fclose(fout);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10, 10, 10);
    gen_one(10, 10, 10);
    gen_one(1000, 1000, 1000);
    gen_one(1000, 1000, 1000);
    gen_one(1e5, 1e18, 1000);
    gen_one(1e5, 1e18, 1000);
    gen_one(1e5, 1e18, 1e5);
    gen_one(1e5, 1e18, 1e5);
    gen_one(1e5, 1e18, 1e5);
    gen_one(1e5, 1e18, 1e5);
}