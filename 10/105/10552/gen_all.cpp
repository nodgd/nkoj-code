#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10552);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int a[MAX_N], w[MAX_N];

void gen_one(int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % 2;
        if (i > N / 2 && Rand() % 50) a[i] = a[i - 1];
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        w[i] = Rand() >> 1;
        fprintf(f, "%d%c", w[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int op = Rand() % 2 + 1, x, y;
        if (op == 1) {
            x = Rand() % N + 1;
            y = Rand() >> 1;
        } else {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
            if (x > y) swap(x, y);
        }
        fprintf(f, "%d %d %d\n", op, x, y);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10, 10);
    gen_one(100, 100);
    gen_one(1e3, 1e3);
    gen_one(1e4, 1e4);
    gen_one(1e5, 1e5);
    return 0;
}