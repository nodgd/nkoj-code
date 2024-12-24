#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11878);
int pid;
char fn[1000];

const int MAX_N = 5000 + 5;

void gen_one(int N, double R) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N];
    if (N == 5000) for (; N > 2 && Rand() % 3; N --);

    for (int i = 1; i <= N; i ++) a[i] = i;
    shuffle(a + 1, a + 1 + N, Rand);
    if (R != 0.01) {
        for (int i = 1; i < N; i ++) {
            if (a[i] > a[i + 1]) swap(a[i], a[i + 1]);
        }
    }
    for (int i = 1, j; i <= N * R; i ++) {
        do {
            j = Rand() % N + 1;
        } while (a[j] == -1);
        a[j] = -1;
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2, 0.5);
    gen_one(2, 1.0);
    gen_one(3, 0.5);
    gen_one(3, 1.0);
    gen_one(20, 0.5);
    gen_one(300, 0.5);
    gen_one(5000, 0.01);
    gen_one(5000, 0.30);
    gen_one(5000, 0.70);
    gen_one(5000, 0.99);
    return 0;
}