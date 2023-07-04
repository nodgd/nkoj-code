#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xcf1787);
int pid;
char fn[10000];

const int MAX_N = 1000000 + 5;

int N, a[MAX_N];

void gen_one_rand(int N, FILE *&f) {
    int A = 1e6;
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % (A << 1 | 1) - A;
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
}
void gen_one_corner(int N, int Ty, FILE *&f) {
    int a = Ty == 1 ? 1e6 : -1e6;
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a, i < N ? ' ' : '\n');
    }
}
void gen_one_high(int N, FILE *&f) {
    int A = 1e6;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % (A + 1);
    }
    int l = 1, r = N;
    (Rand() & 1 ? l : r) = Rand() % N + 1;
    for (int i = l; i <= r; i ++) {
        a[i] = -a[i];
    }
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
}

void gen_small() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 10000;
    fprintf(f, "%d\n", T);
    for (int n = 1, t = 1; n <= 6; n ++, t *= n) {
        for (int tid = 1; tid <= t; tid ++) {
            if (T -- > 0) gen_one_rand(n, f);
        }
        if (T -- > 0) gen_one_corner(n, 1, f);
        if (T -- > 0) gen_one_corner(n, -1, f);
    }
    for (int tid = 1; tid <= T; tid ++) {
        int ty = Rand() % 3;
        if (ty == 0) gen_one_rand(100, f);
        else gen_one_high(100, f);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen_big(int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "1\n");
    if (Ty == -1 || Ty == 1) {
        gen_one_corner(1e6, Ty, f);
    } else if (Ty == 5) {
        gen_one_rand(1e6, f);
    } else {
        gen_one_high(1e6, f);
    }
    
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_small();
    gen_big(-1);
    gen_big(1);
    gen_big(5);
    gen_big(6);
    return 0;
}