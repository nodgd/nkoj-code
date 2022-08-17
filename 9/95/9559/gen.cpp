#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9559);
int pid;
char fn[100];


const int MAX_N = 100 + 5;
const int MAX_M = 20 + 5;

int N, M, K;
int a[MAX_M], v[MAX_M];
int b[MAX_N], e[MAX_N][MAX_M];

void gen(int N_, int M_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    M = M_;
    int V = 100;
    for (int i = 1; i <= N * 2; i ++) {
        b[i] = 0;
        for (int j = 1; j <= M; j ++) {
            e[i][j] = 0;
        }
    }
    for (int i = 1; i <= M; i ++) {
        a[i] = 0;
        v[i] = Rand() % V + 1;
    }
    int n = Rand() % N + 1;
    for (int i = 1, j; i <= n; i ++) {
        do {
            j = Rand() % N + 1;
        } while (b[j]);
        do {
            b[j] = Rand() % M + 1;
        } while (a[b[j]] >= 5);
        do {
            b[j + N] = Rand() % M + 1;
        } while (a[b[j + N]] >= 5);
        a[b[j]] ++;
        a[b[j + N]] ++;
        e[j][b[j]] = 1;
        e[j + N][b[j + N]] = 1;
    }
    for (int j = 1; j <= M; j ++) {
        while (a[j] + 2 <= 5 && Rand() % 10 == 0) {
            a[j] += 2;
        }
        while (Rand() % 10 == 0) {
            int i = Rand() % (N * 2) + 1;
            e[i][j] = 1;
        }
    }
    K = 0;
    for (int i = 1; i <= N * 2; i ++) {
        for (int j = 1; j <= M; j ++) {
            K += e[i][j];
        }
    }
    fprintf(f, "%d %d %d\n", N, M, K);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d%c", a[i], i < M ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d%c", v[i], i < M ? ' ' : '\n');
    }
    for (int i = 1; i <= N * 2; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (e[i][j]) {
                fprintf(f, "%d %d\n", i, j);
            }
        }
    }
    fclose(f);
}

int main() {
    for (int i = 1; i <= 15; i ++) {
        gen(5, 5);
    }
    for (int i = 1; i <= 5; i ++) {
        gen(50, 20);
    }
    return 0;
}