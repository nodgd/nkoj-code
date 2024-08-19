#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x112b);
int sid, pid;
char fn[1000];

const int MAX_N = 5000 + 5;

void gen_one(int N, int M, int Q, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d %d %d\n", N, M, Q);
    int W = 1e5;
    for (int i = 1; i <= N; i ++) {
        int w = Rand() % W + 1;
        fprintf(f, "%d%c", w, i < N ? ' ' : '\n');
    }
    static int p[MAX_N], sp[MAX_N];
    for (int i = 1, t; i <= N; i ++) {
        p[i] = Rand() % 1000 + 1;
        for (t = 20; 1 << t > p[i]; t = Rand() % 20);
        p[i] >>= t;
        if (Ty == "rand") p[i] = 1;
        sp[i] = sp[i - 1] + p[i];
    }
    for (int i = 1; i <= Q; i ++) {
        int k = Rand() % sp[N] + 1;
        k = lower_bound(sp + 1, sp + 1 + N, k) - sp;
        fprintf(f, "%d%c", k, i < Q ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}


int main() {
    sid = 1, pid = 0;
    gen_one(1, 1, 1);
    gen_one(1, 15, 1);
    gen_one(10, 15, 1);
    gen_one(1, 15, 5000);
    gen_one(10, 2, 5000);
    gen_one(10, 3, 5000);
    gen_one(10, 5, 5000);
    gen_one(10, 9, 5000);
    gen_one(10, 15, 5000);

    sid = 2, pid = 0;
    gen_one(1, 2, 5000);
    gen_one(2, 2, 5000);
    gen_one(3, 2, 5000);
    gen_one(10, 2, 5000);
    gen_one(50, 2, 5000);
    gen_one(5000, 2, 5000);
    gen_one(10, 2, 1);
    gen_one(10, 2, 2);

    sid = 3, pid = 0;
    gen_one(5000, 15, 400, "rand");
    gen_one(5000, 15, 400, "rand");
    gen_one(5000, 15, 400, "rand");

    sid = 4, pid = 0;
    gen_one(20, 15, 1000);
    gen_one(100, 15, 1000);
    gen_one(100, 5, 1000);
    gen_one(5000, 5, 1000);
    gen_one(10, 8, 1000);
    gen_one(10, 2, 1000);
    gen_one(10, 5, 1000);
    gen_one(500, 15, 1000);
    gen_one(100, 2, 1000);
    gen_one(100, 3, 1000);

    sid = 5, pid = 0;
    gen_one(20, 15, 5000);
    gen_one(100, 15, 5000);
    gen_one(100, 5, 5000);
    gen_one(5000, 5, 5000);
    gen_one(10, 8, 5000);
    gen_one(10, 2, 5000);
    gen_one(10, 5, 5000);
    gen_one(500, 15, 5000);
    gen_one(100, 2, 5000);
    gen_one(100, 3, 5000);
    return 0;
}