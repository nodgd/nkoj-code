#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(1430);
int pid;
char fn[1000];

const int MAX_N = 200 + 5;
const int MAX_M = 20000 + 5;
int N, M, a[MAX_N], b[MAX_M];

void gen_write() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", N);
    shuffle(b + 1, b + 1 + M, Rand);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d%c", b[i], i < M ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen1(int ty) {
    N = 200;
    int A = 1e5;
    a[1] = Rand() % A + 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = a[1];
    }
    M = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j < i; j ++) {
            b[++ M] = a[i] + a[j];
        }
    }
    sort(b + 1, b + 1 + M);
    if (ty) b[M] ++;
    gen_write();
}
void gen2(int ty) {
    N = 200;
    int A = 1e5, d;
    d = A / N, d -= Rand() % 5;
    do {
        a[1] = Rand() % A + 1;
    } while (a[1] + d * (N - 1) > A);
    for (int i = 1; i <= N; i ++) {
        a[i] = a[1] + (i - 1) * d;
    }
    M = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j < i; j ++) {
            b[++ M] = a[i] + a[j];
        }
    }
    sort(b + 1, b + 1 + M);
    if (ty) b[M] ++;
    gen_write();
}

int main() {
    gen1(0);
    gen1(0);
    gen2(1);
    gen2(1);
}