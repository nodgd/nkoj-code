#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xcf1830e);
int pid;
char fn[1000];

const int MAX_N = 500000 + 5;

int N, Q, a[MAX_N];

void gen_one(int N_, int Q_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, Q = Q_;
    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) a[i] = i;
    shuffle(a + 1, a + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i + 1 < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int x, y;
        do {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
        } while (x >= y);
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(500, 50);
    gen_one(5000, 500);
    gen_one(50000, 5000);
    gen_one(50000, 50000);
    gen_one(500000, 50000);
    return 0;
}