#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 1000 + 5;

mt19937 Rand;
int pid, qid;
int N;
i64 K;
int fath[MAX_N];

void gen_limit() {
    N = 1000;
    if (Rand() % 3) N -= Rand() % (N / 10);
    K = pid == 1 ? 1e2 :
        pid == 2 ? 1e3 :
        pid == 3 ? 1e4 :
        pid == 4 ? 1e5 :
        pid == 5 ? 1e7 :
        pid == 6 ? 1e12 :
        -1;
    if (qid != 9) K -= Rand() % (K / 3);
}
void gen_write() {
    static char fn[100];
    sprintf(fn, "data/%d-%02d.in", pid, ++ qid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %lld\n", N, K);
    for (int i = 2; i <= N; i ++) {
        fprintf(f, "%d%c", fath[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.ans", pid, qid, pid, qid);
    int t = clock();
    system(fn);
    printf("pid=%d, qid=%d, clock=%d\n", pid, qid, clock() - t);
}
void gen_line() {
    gen_limit();
    for (int i = 2; i <= N; i ++) {
        fath[i] = i - 1;
    }
    gen_write();
}
void gen_star() {
    gen_limit();
    for (int i = 2; i <= N; i ++) {
        fath[i] = 1;
    }
    gen_write();
}
void gen_binary() {
    gen_limit();
    for (int i = 2; i <= N; i ++) {
        fath[i] = i >> 1;
    }
    gen_write();
}
void gen_random() {
    gen_limit();
    for (int i = 2; i <= N; i ++) {
        fath[i] = Rand() % (i - 1) + 1;
    }
    gen_write();
}
void gen_tall() {
    gen_limit();
    for (int i = 2; i <= N; i ++) {
        fath[i] = i - 1 - Rand() % 5;
        fath[i] = max(fath[i], 1);
    }
    gen_write();
}
void gen_mix() {
    gen_limit();
    for (int i = 2; i <= N; i ++) {
        fath[i] = i >> 1;
        if (i > N * 0.25) fath[i] = Rand() % 3 + 1;
        if (i > N * 0.50) fath[i] = i - 1;
        if (i > N * 0.75) fath[i] = Rand() % (i - 1) + 1;
    }
    gen_write();
}

int main() {
    Rand.seed(0x90f90f);

    pid = 1, qid = 0;
    gen_line();
    gen_random();
    gen_binary();
    gen_star();
    gen_tall();
    gen_mix();
    gen_mix();
    gen_mix();
    gen_mix();

    pid = 2, qid = 0;
    gen_line();
    gen_random();
    gen_binary();
    gen_star();
    gen_tall();
    gen_mix();
    gen_mix();
    gen_mix();
    gen_mix();

    pid = 3, qid = 0;
    gen_line();
    gen_random();
    gen_binary();
    gen_star();
    gen_tall();
    gen_mix();
    gen_mix();
    gen_mix();
    gen_mix();

    pid = 4, qid = 0;
    gen_line();
    gen_random();
    gen_binary();
    gen_star();
    gen_tall();
    gen_mix();
    gen_mix();
    gen_mix();
    gen_mix();

    pid = 5, qid = 0;
    gen_line();
    gen_random();
    gen_binary();
    gen_star();
    gen_tall();
    gen_mix();
    gen_mix();
    gen_mix();
    gen_mix();

    pid = 6, qid = 0;
    gen_line();
    gen_random();
    gen_binary();
    gen_star();
    gen_tall();
    gen_mix();
    gen_mix();
    gen_mix();
    gen_mix();

    return 0;
}