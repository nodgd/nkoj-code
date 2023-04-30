#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10421);
int pid;
char fn[1000];

const int MAX_N = 10000 + 5;

int N, a[MAX_N], p[MAX_N], q[MAX_N];

void gen_one(int N_, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    for (int i = 0; i < N << 1; i ++) a[i] = i;
    shuffle(a, a + N + N, Rand);
    for (int i = 0; i < N; i ++) p[i] = q[i] = i;
    sort(p, p + N, [] (int i, int j) {
        return a[i] < a[j];
    });
    sort(q, q + N, [] (int i, int j) {
        return a[N + i] < a[N + j];
    });
    if (Ty == 2) {
        for (int i = 0; i < N; i ++) q[i] = -1;
    } else if (Ty == 0) {
        for (int i = 0; i < N; i ++) q[i] = Rand() % 2 ? q[i] : -1;
    }
    fprintf(f, "%d\n", N);
    for (int i = 0; i < N; i ++) {
        fprintf(f, "%d%c", p[i] + 1, i + 1 < N ? ' ' : '\n');
    }
    for (int i = 0; i < N; i ++) {
        fprintf(f, "%d%c", q[i] + 1, i + 1 < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(5, 0);
    gen_one(5, 0);
    gen_one(5, 0);
    gen_one(5, 0);

    gen_one(100, 1);
    gen_one(100, 1);
    gen_one(100, 1);
    gen_one(100, 1);
    gen_one(100, 1);

    gen_one(100, 2);
    gen_one(100, 2);
    gen_one(100, 2);
    gen_one(100, 2);
    gen_one(100, 2);

    gen_one(100, 0);
    gen_one(100, 0);
    gen_one(100, 0);
    gen_one(100, 0);
    gen_one(100, 0);
    gen_one(100, 0);
    return 0;
}