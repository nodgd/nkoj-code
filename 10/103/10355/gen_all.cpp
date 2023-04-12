#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x10355);
int pid;
char fn[1000];

const int MAX_N = 1000000 + 5;

long long a[MAX_N];

void gen_a(int N) {
    long long A = 1e12;
    if (Rand() % 4 == 0) A = 10;
    int ty = Rand() % 5;
    if (pid == 2) {
        static int x;
        ty = x >> 1;
        x ++;
    } else if (pid >= 3) {
        ty = pid - 3;
    }
    if (N <= 3 || ty == 0) {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % A + 1;
        }
    } else if (ty == 1) {
        long long x = Rand() % A + 1;
        for (int i = 1; i <= N; i ++) {
            a[i] = x;
        }
    } else if (ty == 2) {
        long long x = Rand() % A + 1;
        long long y = Rand() % A + 1;
        int k = Rand() % (N + 1);
        for (int i = 1; i <= N; i ++) {
            a[i] = i <= k ? x : y;
        }
    } else if (ty == 3) {
        for (int i = 1; i <= N; i ++) {
            do {
                long long x = Rand() % 41;
                x = 1 << x;
                a[i] = Rand() % x + 1;
            } while (a[i] > A);
        }
    } else if (ty == 4) {
        for (int i = 1; i <= N; i ++) {
            a[i] = a[i - 1];
            if (i == 1 || Rand() % 10 == 0) a[i] = Rand() % A + 1;
        }
    }
}

void gen_small() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 10000, N;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        N = tid <= 3 ? 1 :
            tid <= 7 ? 2 :
            tid <= 15 ? 3 :
            tid <= 100 ? 4 :
            tid <= 1000 ? 5 :
            Rand() % 95 + 6;
        gen_a(N);
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%lld%c", a[i], i < N ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "data/%d.out", pid);
    f = fopen(fn, "w");
    fclose(f);
    // sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    // system(fn);
}

void gen_big(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    int SN = 1e6;
    int T = ceil(SN / N_);
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = min(N_, SN);
        SN -= N;
        gen_a(N);
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%lld%c", a[i], i < N ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "data/%d.out", pid);
    f = fopen(fn, "w");
    fclose(f);
    // sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    // system(fn);
}

int main() {
    gen_small();
    gen_big(1e5);
    for (int i = 1; i <= 5; i ++) {
        gen_big(1e6);
    }
    return 0;
}