#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xcf1801b);
int pid;
char fn[1000];

const int MAX_N = 500000 + 5;

int T, N;
int a[MAX_N], b[MAX_N];

void gen_small(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    T = 1000;
    int A = 1e9;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        N = N_;
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % (A + 1);
            if (tid <= 50) {
                int k = Rand() % 4;
                if (k == 0) a[i] = 0;
                if (k == 1) a[i] = A;
            }
            
            b[i] = Rand() % (A + 1);
            if (tid <= 50) {
                int k = Rand() % 4;
                if (k == 0) b[i] = 0;
                if (k == 1) b[i] = A;
            }
            fprintf(f, "%d %d\n", a[i], b[i]);
        }
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen_big(int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    T = 1;
    int A = 1e9;
    fprintf(f, "%d\n", T);
    N = 500000;
    fprintf(f, "%d\n", N);
    if (Ty == 0) {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % (A + 1);
            b[i] = Rand() % (A + 1);
        }
    } else if (Ty == 1) {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % (A + 1);
            b[i] = Rand() % (A + 1);
            if (Rand() % 100 && i != 1 && i != N / 2 + 1) {
                if (i <= N * 0.5) {
                    a[i] = a[i - 1];
                } else {
                    b[i] = b[i - 1];
                }
            }
        }
    } else if (Ty == 2) {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % (A + 1);
            do {
                b[i] = A - a[i];
                b[i] += Rand() % (A / 10);
                b[i] -= Rand() % (A / 10);
            } while (b[i] < 0 || b[i] > A);
        }
    } else if (Ty == 3) {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % (A + 1);
            b[i] = Rand() % (A + 1);
        }
        for (int i = 1; i <= 10; i ++) {
            int l, r;
            do {
                l = Rand() % N + 1;
                r = Rand() % N + 1;
            } while (l > r || l + N / 10 < r);
            if (Rand() % 2) {
                sort(a + l, a + r + 1);
            } else {
                sort(b + l, b + r + 1);
            }
        }
    } else {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % (A + 1);
            b[i] = Rand() % (A + 1);
        }
        for (int i = 1; i <= 3; i ++) {
            int j = Rand() % N + 1;
            a[j] = b[j] = A;
            (Rand() & 1 ? a[j] : b[j]) -= Rand() % 10 + 1;
        }
    }

    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", a[i], b[i]);
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_small(2);
    gen_small(3);
    gen_small(4);
    gen_small(5);
    gen_small(500);

    gen_big(0);
    gen_big(1);
    gen_big(2);
    gen_big(3);
    gen_big(4);
}