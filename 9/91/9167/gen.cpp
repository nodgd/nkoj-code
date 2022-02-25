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
    Rand.seed(0x919b);
    for (int pid = 1; pid <= 20; pid ++) {
        static char fn[100];
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");

        int T, N, M, K;
        T = 10;
        K = pid <= 3 ? 1 :
            pid <= 6 ? 2 :
            pid <= 10 ? 3 :
            pid <= 18 ? 4 :
            5;
        fprintf(f, "%d\n", T);
        for (int tid = 1; tid <= T; tid ++) {
            if (pid <= 10) N = M = 55;
            else N = M = 120;
            if (tid == 1) N = 1;
            else if (tid == 2) M = 1;
            else if (tid == 3) N = K + 1;
            else if (tid == 4) M = K + 1;
            else if (tid == 5) N -= Rand() % 5;
            else if (tid == 6) M -= Rand() % 5;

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
        }
        fclose(f);
    }
    return 0;
}