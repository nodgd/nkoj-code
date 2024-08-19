#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11258);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

void gen_one(int N_, int K_, int SN) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = SN / N_;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int n = N_;
        int k = Rand() % (N_ - 1) + 2;
        if (K_ == 2) k = 2;
        else if (tid & 1) k = Rand() % 9 + 2;
        n -= (n - 1) % (k - 1);
        fprintf(f, "%d %d\n", n, k);
        static int a[MAX_N];
        int A = 1e9;
        for (int i = 1; i <= n; i ++) {
            a[i] = Rand() % A + 1;
            if (i > 5 && Rand() % 5 == 0) {
                a[i] = a[i - 1 - Rand() % 5];
            }
            if (i > 500 && Rand() % 5 == 0) {
                a[i] = a[i - 1 - Rand() % 500];
            }
            fprintf(f, "%d%c", a[i], i < n ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10, 0, 100);
    gen_one(1e5, 2, 1e6);
    gen_one(1e3, 0, 5e3);
    gen_one(1e5, 0, 1e6);
    gen_one(20, 0, 1e6);
}