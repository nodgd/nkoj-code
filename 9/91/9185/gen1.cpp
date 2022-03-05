#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

int pid;
char fn[100];

const int MAX_N = 200000 + 5;

int N, D, M, A, B;
int fath[MAX_N], dep[MAX_N], p[MAX_N];
int a[MAX_N], b[MAX_N];

int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        Rand.seed(x);
    }
    for (pid = 1; pid <= 1; pid ++) {
        sprintf(fn, "datax.in", pid);
        FILE *f = fopen(fn, "w");

        N = 100000;
        A = 100000;
        B = A / 100;
        // A = B = 10;
        dep[1] = D = 0;
        for (int i = 2; i <= N; i ++) {
            int j = Rand() % (i - 1) + 1;
            fath[i] = j;
            dep[i] = dep[j] + 1;
            D = max(D, dep[i]);
        }
        
        M = Rand() % D + 1;

        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(p + 1, p + 1 + N, Rand);
        for (int i = 1; i <= N; i ++) {
            b[i] = Rand() % B + 1;
            a[i] = Rand() % A + 1;
            while (M == -1 && a[i] < b[i] * 0.1) {
                a[i] = Rand() % A + 1;
            }
        }

        fprintf(f, "%d %d\n", N, M);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
        }
        for (int i = 2; i <= N; i ++) {
            int x = p[i], y = p[fath[i]];
            if (Rand() & 1) swap(x, y);
            fprintf(f, "%d %d\n", x, y);
        }
        fclose(f);
    }
    return 0;
}