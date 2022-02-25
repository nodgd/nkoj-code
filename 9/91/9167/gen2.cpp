#include <bits/stdc++.h>

using namespace std;

typedef __uint128_t u128;
mt19937_64 Rand;
u128 a[120 + 5];

void write(u128 x, FILE *f) {
    static char o[100];
    int i = 0;
    if (!x) o[i ++] = '0';
    for (; x; x /= 10) o[i ++] = x % 10 + '0';
    for (; i --; fputc(o[i], f)); 
}

int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.out", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        Rand.seed(x);
    }

    FILE *f = fopen("datax5.in", "w");
    int T, N, M, K;
    T = 10;
    N = 120;
    M = 120;
    K = 5;

    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {

        u128 m = 1;
        m = (m << M) - 1;
        for (int i = 1; i <= N; i ++) {
            u128 x = Rand();
            x = x << 64 | Rand();
            a[i] = x & m;
        }
        if (tid == 5 || tid == 6) {
            a[Rand() % N + 1] = 0;
        }
        if (tid == 6 || tid == 7) {
            a[Rand() % N + 1] = m;
        }
        

        fprintf(f, "%d %d %d\n", N, M, K);
        for (int i = 1; i <= N; i ++) {
            write(a[i], f);
            fprintf(f, "%c", i < N ? ' ' : '\n');
        }
        fprintf(f, "\n");
    }
    return 0;
}