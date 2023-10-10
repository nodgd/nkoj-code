#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x1080b);
int sid, pid;
char fn[1000];

const int MAX_N = 2000000 + 5;

void gen_one(int N, string Ty_k, string Ty_a) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int A = 1e9, K = -1;
    static int a[MAX_N];
    if (Ty_k == "kmin") K = 3;
    if (Ty_k == "ksml") K = Rand() % min(N / 6, (int)pow(N, 0.667)) + 1;
    if (Ty_k == "kmid") K = N / 6 + Rand() % (N / 3) + 1;
    if (Ty_k == "kbig") K = N - min(N / 2, (int)(Rand() % (int)pow(N, 0.667))) + 1;
    if (Ty_k == "kmax") K = N;

    if (Ty_a == "rand0") {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % A + 1;
        }
    } else if (Ty_a == "rand1") {
        for (int i = 1; i <= N; i ++) {
            a[i] = 0;
            for (int j = 1; j <= 5; j ++) {
                int t = Rand() % A + 1;
                a[i] = max(a[i], t);
            }
        }
        for (int k = 1; k <= K; k ++) {
            int i = Rand() % N + 1;
            for (int j = 1; j <= 5; j ++) {
                int t = Rand() % (A / 100) + 1;
                a[i] = min(a[i], t);
            }
        }
    } else if (Ty_a == "rand2") {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % (A / 10) + 1;
            if (i & 1) a[i] = A + 1 - a[i];
        }
    } else if (Ty_a == "sort") {
        static int b[MAX_N];
        for (int i = 1; i <= N; i ++) {
            b[i] = Rand() % A + 1;
        }
        sort(b + 1, b + 1 + N);
        if (Rand() & 1) reverse(a + 1, a + 1 + N);
        int k = Rand() % N + 1;
        for (int i = 1; i <= N; i ++) {
            if (i + k > N) k -= N;
            a[i] = b[i + k];
        }
    } else if (Ty_a == "best") {
        int t = Rand() % (A / 5) + 1;
        for (int i = 1; i <= N; i ++) a[i] = 0;
        for (int i = 1, j; i <= K; i ++) {
            do {
                j = Rand() % N + 1;
            } while (a[j]);
            a[j] = 1;
        }
        int la = 0;
        for (int i = 1; i <= N; i ++) {
            if (a[i]) {
                int am = t - la;
                a[i] = Rand() % am + 1;
                la = a[i];
            } else {
                a[i] = A - Rand() % (A / 3);
            }
        }
    } else if (Ty_a == "max") {
        for (int i = 1; i <= N; i ++) {
            a[i] = A;
            if (Rand() % 20 == 0) a[i] -= Rand() % (A / 10);
        }
    }

    fprintf(f, "%d %d\n", N, K);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        assert(1 <= a[i] && a[i] <= A);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    int n = 20;
    sid = 1, pid = 0;
    gen_one(n, "kmin", "rand0");
    gen_one(n, "ksml", "rand0");
    gen_one(n, "kmid", "rand0");
    gen_one(n, "kmid", "rand1");
    gen_one(n, "kmid", "rand2");
    gen_one(n, "kbig", "rand0");
    gen_one(n, "kbig", "best");
    gen_one(n, "kmax", "sort");

    n = 100;
    sid = 2, pid = 0;
    gen_one(n, "kmin", "rand0");
    gen_one(n, "ksml", "rand0");
    gen_one(n, "kmid", "rand0");
    gen_one(n, "kmid", "rand1");
    gen_one(n, "kmid", "rand2");
    gen_one(n, "kbig", "rand0");
    gen_one(n, "kbig", "best");
    gen_one(n, "kmax", "sort");

    n = 1000;
    sid = 3, pid = 0;
    gen_one(n, "kmin", "rand0");
    gen_one(n, "ksml", "rand0");
    gen_one(n, "kmid", "rand0");
    gen_one(n, "kmid", "rand1");
    gen_one(n, "kmid", "rand2");
    gen_one(n, "kbig", "rand0");
    gen_one(n, "kbig", "best");
    gen_one(n, "kmax", "sort");

    n = 100000;
    sid = 4, pid = 0;
    gen_one(n, "kmin", "rand0");
    gen_one(n, "ksml", "rand0");
    gen_one(n, "kmid", "rand0");
    gen_one(n, "kmid", "rand1");
    gen_one(n, "kmid", "rand2");
    gen_one(n, "kbig", "rand0");
    gen_one(n, "kbig", "best");
    gen_one(n, "kmax", "sort");

    n = 5e5;
    sid = 5, pid = 0;
    gen_one(n, "kmin", "rand0");
    gen_one(n, "kmin", "best");
    gen_one(n, "ksml", "rand0");
    gen_one(n, "ksml", "sort");
    gen_one(n, "ksml", "best");
    gen_one(n, "kmid", "rand0");
    gen_one(n, "kmid", "rand1");
    gen_one(n, "kmid", "rand2");
    gen_one(n, "kmid", "best");
    gen_one(n, "kmid", "sort");
    gen_one(n, "kmid", "max");
    gen_one(n, "kbig", "rand0");
    gen_one(n, "kbig", "sort");
    gen_one(n, "kbig", "best");
    gen_one(n, "kmax", "sort");
    gen_one(n, "kmax", "best");
    gen_one(n, "kmax", "max");
    return 0;
}