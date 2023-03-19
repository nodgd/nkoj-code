#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0xcf1804d);
int pid;
char fn[1000];

const int MAX_N = 500000 + 5;

int N, M;
char s[MAX_N];

void gen_small(int M_, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    M = M_, N = 1 << M;
    if (Ty == 1) {
        N = 500000 / M;
    }
    static unsigned long long a[MAX_N];
    if (Ty == 0) {
        for (int i = 1; i <= N; i ++) {
            a[i] = i - 1;
        }
        shuffle(a + 1, a + 1 + N, Rand);
    } else {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % (1ull << M);
        }
    }

    
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < M; j ++) {
            s[j] = (a[i] >> j & 1) + '0';
        }
        s[M] = 0;
        fprintf(f, "%s\n", s);
    }
    fclose(f);

    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen_rand(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    M = 500000 / N;
    M -= M & 3;
    fprintf(f, "%d %d\n", N, M);
    
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < M; j ++) s[j] = '0';
        int m = Rand() % (M + 1);
        if (pid == 17) m = M;
        if (pid == 18) m = 0;
        if (pid == 19 || pid == 16 && i == 1) {
            s[0] = '0' + (Rand() & 1);
            for (int j = 1; j < M; j ++) {
                if (s[j - 1] == '1') {
                    s[j] = Rand() % 10 ? s[j - 1] : '0';
                } else {
                    s[j] = Rand() % 100 ? s[j - 1] : '1';
                }
            }
        } else {
            for (int k = 1, j; k <= m; k ++) {
                do {
                    j = Rand() % M;
                } while (s[j] == '1');
                s[j] = '1';
            }
        }
        s[M] = 0;
        fprintf(f, "%s\n", s);
    }
    fclose(f);

    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


int main() {
    gen_small(4, 0);
    gen_small(4, 1);
    gen_small(8, 0);
    gen_small(8, 1);
    gen_small(12, 0);
    gen_small(12, 1);
    gen_small(16, 1);
    gen_small(24, 1);
    gen_small(32, 1);
    gen_small(60, 1);

    gen_rand(1000);
    gen_rand(100);
    gen_rand(10);
    gen_rand(2);
    gen_rand(2);
    gen_rand(2);
    gen_rand(1);
    gen_rand(1);
    gen_rand(1);
    gen_rand(1);
    return 0;
}