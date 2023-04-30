#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(10433);
int pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 100000 + 5;

int N;
i64 a[MAX_N];

void gen_one(int N_, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    i64 A = 1e18;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
    }
    if (Ty == 1) {
        a[1] = 0;
        for (int i = 2; i <= N; i ++) {
            a[1] ^= a[i];
        }
    } else if (Ty == 2 || Ty == 3) {
        int k = Rand() % (N / 4) + Ty;
        for (int i = 1, j; i <= k; i ++) {
            do {
                j = Rand() % N + 1;
            } while (a[j] == 1);
            a[j] = 1;
        }
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%lld%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e5, 0);
    gen_one(1e5, 0);
    gen_one(1e5, 1);
    gen_one(1e5, 2);
    gen_one(1e5, 3);
    return 0;
}