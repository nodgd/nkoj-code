#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x99b);
char fn[1000];
int sid, pid;

const int MAX_N = 10 + 5;

int N, M, a[MAX_N], b[MAX_N];

void gen_write() {
    long long A = 0, B = 0;
    for (int i = 1; i <= N; i ++) {
        A += a[i];
    }
    for (int i = 1; i <= M; i ++) {
        B += b[i];
    }
    if (A > B) {
        for (int i = 1; i <= N; i ++) {
            a[i] = (1ll * a[i] * B + A - 1) / A;
        }
    } else {
        for (int i = 1; i <= M; i ++) {
            b[i] = (1ll * b[i] * A + B - 1) / B;
        }
    }

    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d%c", b[i], i < M ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}
void gen_rand(int N_, int M_) {
    N = N_, M = M_;
    int A = 1e9;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
    }
    for (int i = 1; i <= M; i ++) {
        b[i] = Rand() % A + 1;
    }
    gen_write();
}
void gen_pow(int N_, int M_, int ty) {
    N = N_, M = M_;
    int A = 1e9;
    for (int i = 1; i <= N; i ++) {
        int A_ = pow(A, 1.0 * i / N);
        a[i] = Rand() % A_ + 1;
    }
    for (int i = 1; i <= M; i ++) {
        int B_ = ty == 1 ? A : pow(A, 1.0 * i / M);
        b[i] = Rand() % B_ + 1;
    }
    if (Rand() & 1) {
        for (int i = 1; i <= N || i <= M; i ++) {
            swap(a[i], b[i]);
        }
        swap(N, M);
    }
    gen_write();
}

int main() {
    sid = 1, pid = 0;
    gen_rand(1, 1);
    gen_rand(1, 2);
    gen_rand(2, 2);
    gen_pow(2, 2, 1);
    gen_pow(2, 2, 2);

    sid = 2, pid = 0;
    gen_rand(1, 4);
    gen_rand(4, 3);
    gen_rand(4, 4);
    gen_pow(4, 4, 1);
    gen_pow(4, 4, 2);
    gen_pow(4, 2, 1);

    sid = 3, pid = 0;
    gen_rand(2, 6);
    gen_rand(6, 3);
    gen_rand(5, 5);
    gen_rand(6, 6);
    gen_pow(6, 1, 1);
    gen_pow(3, 6, 1);
    gen_pow(6, 6, 2);

    sid = 4, pid = 0;
    gen_rand(7, 1);
    gen_rand(4, 7);
    gen_rand(6, 7);
    gen_rand(7, 7);
    gen_pow(7, 2, 1);
    gen_pow(7, 5, 1);
    gen_pow(7, 7, 2);

    return 0;
}