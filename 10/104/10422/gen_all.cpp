#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10422);
int sid, pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int N, M;
long long K;
int a[MAX_N];

void gen_one(int N_, int M_, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_;
    M -= Rand() % (M / 20);
    if (Ty == "sum_a") {
        for (int i = 1; i <= N; i ++) a[i] = 0;
        for (int i = 1; i <= 1e6; i ++) {
            int j = Rand() % N + 1;
            if (Rand() % 3 == 0) j = N / j;
            a[j] += 1;
        }
    } else {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % M + 1;
        }
    }
    K = 0;
    for (int i = 1; i <= N; i ++) {
        K += a[i];
    }
    if (Ty == "k0") {
        K = 0;
    } else if (Ty == "k5000") {
        K = min(K / 10, 5000ll);
        K = Rand() % (K + 1);
    } else {
        K = Rand() % (K / 10 + 1);
    }

    fprintf(f, "%d %d %lld\n", N, M, K);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(20, 1e6, "k0");
    gen_one(20, 1e6, "k0");

    sid = 2, pid = 0;
    gen_one(1e5, 5000, "k5000");
    gen_one(1e5, 5000, "k5000");

    sid = 3, pid = 0;
    gen_one(1e5, 5000, "");
    gen_one(1e5, 5000, "");

    sid = 4, pid = 0;
    gen_one(1e5, 1e6, "k0");
    gen_one(1e5, 1e6, "k0");

    sid = 5, pid = 0;
    gen_one(1e5, 1e6, "sum_a");
    gen_one(1e5, 1e6, "sum_a");

    sid = 6, pid = 0;
    gen_one(1e5, 1e6, "");
    gen_one(1e5, 1e6, "");
    
    return 0;
}