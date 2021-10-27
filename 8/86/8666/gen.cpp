#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

struct Point {
    int x, y;
} a[MAX_N], b[MAX_N];

void gen(int N_, int M_, int K_, int Y_, int I, int J) {
    int N, M, K, Y = 0;
    
    static int F = 0;
    static char fn[200];
    F += 2;
    sprintf(fn, "old/01-%03d.txt", F);
    FILE *fi = fopen(fn, "r");
    fscanf(fi, "%d%d%d", &N, &M, &K);
    for (int i = 1; i <= N; i ++) {
        fscanf(fi, "%d%d", &a[i].x ,&a[i].y);
        Y = max(Y, a[i].y);
    }
    for (int i = 1; i <= M; i ++) {
        fscanf(fi, "%d%d", &b[i].x, &b[i].y);
        Y = max(Y, b[i].y);
    }
    fclose(fi);

    if (N > N_) {
        random_shuffle(a + 1, a + 1 + N);
        random_shuffle(a + 1, a + 1 + N);
        random_shuffle(a + 1, a + 1 + N);
        N = N_;
    }
    if (M > M_) {
        random_shuffle(b + 1, b + 1 + M);
        random_shuffle(b + 1, b + 1 + M);
        random_shuffle(b + 1, b + 1 + M);
        M = M_;
    }
    for (K = K_; K > 1 && rand() % 4 == 0; K --);
    K = min(K, M);
    if (Y > Y_) {
        for (int i = 1; i <= N; i ++) {
            a[i].y = 1.0 * a[i].y / Y * Y_ + 0.5;
        }
        for (int i = 1; i <= M; i ++) {
            b[i].y = 1.0 * b[i].y / Y * Y_ + 0.5;
        }
        Y = Y_;
    }

    sprintf(fn, "data/%02d-%03d.in", I, J);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d %d\n", N, M, K);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", a[i].x, a[i].y);
    }
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d\n", b[i].x, b[i].y);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%02d-%03d.in > data/%02d-%03d.out", I, J, I, J);
    system(fn);
}

int main() {
    int N, M, K, Y;
    int I = 0, J = 0;

    N = M = 10, K = 10, Y = 1e9, I ++, J = 0;
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);


    N = M = 1000, K = 10, Y = 1e9, I ++, J = 0;
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);

    N = M = 100000, K = 1, Y = 1e9, I ++, J = 0;
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);

    N = M = 100000, K = 10, Y = 10, I ++, J = 0;
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);

    N = M = 100000, K = 10, Y = 1e9, I ++, J = 0;
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);
    gen(N, M, K, Y, I, ++ J);

    return 0;
}