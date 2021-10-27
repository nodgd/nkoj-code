#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, a[MAX_N << 1];

void gen(int N_, int A, int I, int J) {
    static int F = 7;
    static char fn[200];
    sprintf(fn, "old/01-%03d.txt", ++ F);
    FILE *fi = fopen(fn, "r");
    fscanf(fi, "%d", &N);
    N = min(N, N_);
    for (int i = 1; i <= N + N; i ++) {
        fscanf(fi, "%d", &a[i]);
    }
    fclose(fi);

    N = min(N, N_);
    for (int i = 1; i <= N; i ++) {
        a[i] %= A;
    }

    sprintf(fn, "data/%02d-%03d.in", I, J);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N + N; i ++) {
        fprintf(f, "%d%c", a[i], i < N + N ? '\n' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%02d-%03d.in > data/%02d-%03d.out", I, J, I, J);
    system(fn);
}

int main() {
    srand(0x122d);
    for (int i = 0; i < 1e9; i += rand());

    int N, A, I = 0, J = 0;

    N = 10, A = 1 << 30, I ++, J = 0;
    gen(N, A, I, ++ J);
    gen(N, A, I, ++ J);

    N = 100, A = 1 << 30, I ++, J = 0;
    gen(N, A, I, ++ J);
    gen(N, A, I, ++ J);
    gen(N, A, I, ++ J);

    N = 2000, A = 1 << 12, I ++, J = 0;
    gen(N, A, I, ++ J);
    gen(N, A, I, ++ J);
    gen(N, A, I, ++ J);

    N = 200000, A = 1 << 1, I ++, J = 0;
    gen(N, A, I, ++ J);
    
    N = 200000, A = 1 << 16, I ++, J = 0;
    gen(N, A, I, ++ J);
    gen(N, A, I, ++ J);
    gen(N, A, I, ++ J);
    gen(N, A, I, ++ J);
    gen(N, A, I, ++ J);

    N = 200000, A = 1 << 30, I ++, J = 0;
    gen(N, A, I, ++ J);
    gen(N, A, I, ++ J);
    gen(N, A, I, ++ J);
    gen(N, A, I, ++ J);
    gen(N, A, I, ++ J);
    gen(N, A, I, ++ J);

    return 0;
}