#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9558);
int pid;
char fn[100];

const int MAX_N = 10 + 5;

int N, M;
int a[MAX_N], b[MAX_N];

void gen() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    do {
        N = (pid - 1) / 5 + 1;
        M = 0;
        int B = 25;
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() & 1;
            b[i] = Rand() % B + 1;
            M += (1 - a[i]) * b[i];
        }
    } while (M <= 1);
    M --;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", a[i], b[i]);
    }
    fclose(f);
}

int main() {
    for (int i = 1; i <= 50; i ++) {
        gen();
    }
    return 0;
}