#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11880);
int pid;
char fn[1000];

const int MAX_N = 500000 + 5;

void gen_one(int N, int K) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N];
    if (K < 0) {
        int p = K == -1 ? 1000 : 5;
        for (int i = 0; i < N; i ++) {
            if (i == 0 || Rand() % p == 0) {
                a[i] = Rand() % N + 1;
            } else {
                a[i] = a[i - 1];
            }
        }
    } else {
        for (int i = 1; i <= N; i ++) a[i - 1] = i;
        shuffle(a, a + N, Rand);
        for (int i = 1; i <= K; i ++) {
            int j = Rand() % N;
            int x = a[(j + Rand() % 3) % N];
            a[j] = a[(j + 1) % N] = a[(j + 2) % N] = x;
        }
    }

    fprintf(f, "%d\n", N);
    for (int i = 0; i < N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(3, 0);
    gen_one(3, 1);
    gen_one(4, 1);
    gen_one(5e3, -2);
    gen_one(5e3, 666);

    gen_one(5e3, -1);
    gen_one(5e3, 5e6);
    gen_one(5e5, -1);
    gen_one(5e5, 5e4);
    gen_one(5e5, 5e8);
    return 0;
}