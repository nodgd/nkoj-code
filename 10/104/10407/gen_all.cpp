#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10407);
int sid, pid;
char fn[1000];

const int MAX_M = 100 + 5;

int N, M, w[MAX_M];

void gen_one(int N_, int M_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_;
    long long s = 1e8, ss = 0;
    for (int i = 0; i <= M << 1; i ++) {
        w[i] = Rand() % (s + 1);
        ss += w[i];
    }
    for (int i = 0; i <= M << 1; i ++) {
        w[i] = 1ll * s * w[i] / ss;
    }
    for (int i = 0; i <= M << 1; i ++) {
        s -= w[i];
        // fprintf(stderr, "%d%c", w[i], i < M << 1 ? ',' : '\n');
    }
    fprintf(stderr, "sid=%d,pid=%d: s=%d\n", sid, pid, s);
    for (; s; s --) {
        int i = Rand() % (M << 1 | 1);
        w[i] ++;
    }

    N = N_, M = M_;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 0; i <= M << 1; i ++) {
        fprintf(f, "%d%c", w[i], i < M << 1 ? ' ' : '\n');
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1, 1);
    gen_one(2, 1);
    gen_one(25, 1);
    gen_one(25, 2);
    gen_one(1, 25);
    gen_one(2, 25);
    gen_one(25, 25);

    sid = 2, pid = 0;
    gen_one(100, 1);
    gen_one(666, 1);
    gen_one(1000, 1);

    sid = 3, pid = 0;
    gen_one(233, 15);
    gen_one(618, 15);
    gen_one(1000, 15);

    sid = 4, pid = 0;
    gen_one(329, 50);
    gen_one(714, 50);
    gen_one(1000, 50);

    return 0;
}