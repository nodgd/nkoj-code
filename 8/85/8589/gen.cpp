#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef __int128_t i128;
const int MAX_N = 200000 + 5;

int v[MAX_N], a[MAX_N], b[MAX_N];
i64 m[MAX_N];

i64 gen_sigma(i64 t0, i64 t1, i64 t2) {
    if (t0 <= 1) return 0;
    i64 s = (t2 - (i128) t1 * t1 / t0) / t0;
    i64 x = 0;
    for (int i = 0; i < 4; i ++) x = x << 15 | rand();
    return x % (s + s / 10 + 1);
}

void gen_write(int N, int Q) {
    static int P = 0;
    static char fn[100];
    sprintf(fn, "%d.in", ++ P);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        fprintf(f, "%d %lld\n", b[i], m[i]);
    }
    fclose(f);
}

void gen(int N, int Q, int n = -1) {
    n = n > 0 ? n : N;
    int V = 1e6;
    for (int i = 1; i <= n; i ++) {
        v[i] = (rand() << 15 | rand()) % (V + 1);
    }
    i64 t0 = N, t1 = 0, t2 = 0;
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % n + 1;
        if (rand() % 3 == 0) j = (rand() << 15 | rand()) % 20 + 1;
        a[i] = v[j];
        t1 += a[i];
        t2 += 1ll * a[i] * a[i];
    }
    for (int i = 1; i <= N; i ++) {
        v[i] = i;
    }
    for (int i = 1; i <= 5; i ++) {
        random_shuffle(v + 1, v + 1 + N);
    }
    for (int i = 1; i <= Q;) {
        int k = min(rand() % 2, Q - i) + 1;
        int x = (rand() << 15 | rand()) % N + 1;
        if (rand() % 5 == 0) {
            x = (rand() << 15 | rand()) % 20 + 1;
            x = v[x];
        }
        for (; k --; i ++) {
            b[i] = x;
        }
    }
    for (int i = 1; i <= 5; i ++) {
        random_shuffle(b + 1, b + 1 + Q);
    }
    for (int i = 1; i <= Q; i ++) {
        int k = b[i], t = v[k] > 0 ? -1 : 1;
        t0 += t;
        t1 += t * a[i];
        t2 += 1ll * t * a[i] * a[i];
        v[k] = t;
        m[i] = gen_sigma(t0, t1, t2);
    }
    gen_write(N, Q);
}

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    gen(2e3, 2e3);
    gen(2e5, 2e1);
    gen(2e5, 2e5, 2e1);
    gen(2e5, 2e5);
    return 0;
}