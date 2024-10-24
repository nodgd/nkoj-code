#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11619 + 233);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N, int n = 0) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N];
    if (n == 0) {
        n = N;
        if (pid % 3 == 2) n = N / (Rand() % 10 + 5);
        if (pid % 3 == 0) n = N / (Rand() % 40 + 20);
        n = max(n, 10);
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % n + 1;
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(10);
    gen_one(10);
    gen_one(10);

    sid = 2;
    gen_one(100);
    gen_one(100);
    gen_one(100);

    sid = 3;
    gen_one(2000);
    gen_one(2000);
    gen_one(2000);

    sid = 4;
    gen_one(2e5, 10);
    gen_one(2e5, 10);
    gen_one(2e5, 10);

    sid = 5;
    gen_one(2e5);
    gen_one(2e5);
    gen_one(2e5);
}