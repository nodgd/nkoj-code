#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9618);
int pid;
char fn[100];

const int MAX_N = 501 + 5;

int N;
int a[MAX_N][MAX_N];

void gen_bad() {
    N = 501;
    int A = 1e6;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            a[i][j] = Rand() % (A * 2 + 1) - A;
        }
    }

    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            fprintf(f, "%d%c", a[i][j], j < N ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen_good() {
    N = 501;
    int A = 1e2;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            a[i][j] = 1;
            a[i][j] *= Rand() % (A + 1);
            a[i][j] *= Rand() % (A + 1);
            a[i][j] *= Rand() % (A + 1);
        }
    }
    A = 1e6;
    int K = 1000;
    for (int k = 1; k <= K; k ++) {
        int x, y, t = 0;
        do {
            int tl = -1e9, tr = 1e9;
            x = Rand() % N + 1;
            y = Rand() % N + 1;
            for (int i = 1; i <= N; i ++) {
                if (i != y) {
                    tl = max(tl, -A - a[x][i]);
                    tr = min(tr, A - a[x][i]);
                }
                if (i != x) {
                    tl = max(tl, a[i][y] - A);
                    tr = min(tr, a[i][y] + A);
                }
            }
            if (tl <= tr) {
                t = Rand() % (tr - tl + 1) + tl;
            }
        } while (t == 0);
        for (int i = 1; i <= N; i ++) {
            if (i != y) {
                a[x][i] += t;
            }
            if (i != x) {
                a[i][y] -= t;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            assert(-A <= a[i][j] && a[i][j] <= A);
        }
    }

    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            fprintf(f, "%d%c", a[i][j], j < N ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_bad();
    gen_good();
    gen_good();
    gen_good();
    gen_good();
    return 0;
}