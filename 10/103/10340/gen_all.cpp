#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x10340);
int pid;
char fn[1000];

int N, M;
char a[20][20];

void gen_rand(int N_, int M_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = "01?"[Rand() % 3];
        }
        a[i][M + 1] = 0;
    }
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%s\n", a[i] + 1);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen_full(int N_, int M_, char c, double p = 1) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (1.0 * Rand() / Rand.max() < p) {
                a[i][j] = c;
            } else {
                do {
                    a[i][j] = "01?"[Rand() % 3];
                } while (a[i][j] == c);
            }
        }
        a[i][M + 1] = 0;
    }
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%s\n", a[i] + 1);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen_construct(int N_, int M_, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '0';
        }
        a[i][M + 1] = 0;
    }
    for (int i = 1; i <= N; i ++) {
        int k = Rand() % (M + 1);
        if (Ty == 2) {
            for (k = 0; k < M && Rand() % 3; k ++);
        }
        for (int j = 1; j <= k; j ++) {
            a[i][j] = '1';
        }
    }
    for (int j = 1; j <= M; j ++) {
        int k = Rand() % (N + 1);
        if (Ty == 2) {
            for (k = 0; k < N && Rand() % 3; k ++);
        }
        for (int i = 1; i <= k; i ++) {
            a[i][j] = '1';
        }
    }
    
    int x = Rand() % 100000000;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int y = Rand() % 100000000;
            if (y < x) {
                a[i][j] = '?';
            }
        }
    }

    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%s\n", a[i] + 1);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    for (int i = 1; i <= 5; i ++) {
        gen_rand(3, 3);
    }
    for (int i = 1; i <= 5; i ++) {
        gen_rand(5, 6);
    }
    for (int i = 1; i <= 3; i ++) {
        int n = 18, m = 18;
        (Rand() & 1 ? n : m) -= 1 + Rand() % 3;
        gen_rand(n, m);
    }
    gen_rand(18, 18);
    gen_rand(18, 18);
    
    gen_full(18, 18, '0');
    gen_full(18, 18, '1');
    gen_full(18, 18, '?');
    gen_full(18, 18, '?', 0.9);
    gen_full(18, 18, '?', 0.8);
    gen_full(16, 18, '?');
    gen_full(18, 16, '?', 0.9);
    gen_full(18, 17, '?', 0.8);
    gen_full(17, 18, '?', 0.8);

    gen_construct(18, 18, 1);
    gen_construct(18, 18, 1);
    gen_construct(18, 18, 2);
    gen_construct(18, 18, 2);
    gen_construct(18, 18, 3);
    gen_construct(18, 18, 3);
}