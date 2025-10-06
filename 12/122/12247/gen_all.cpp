#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12247);
int sid, pid;
char fn[1000];

const int MAX_N = 1000 + 5;
const int MAX_Q = 100000 + 5;

void gen_one(int N, int K, int Q, string Ty = "") {
    sprintf(fn, "data/%02d-%02d.in", sid, ++ pid);
    printf("%s\n", fn);
    FILE *fin = fopen(fn, "w");

    int Qgen = 100000;
    static char op[MAX_N];
    static int qm[MAX_Q], qa[MAX_Q];

    fprintf(fin, "%d %d %d\n", N, K, Qgen);
    for (int i = 1; i < N; i ++) {
        int c = Rand() % 3;
        for (; Ty == "noA" && c == 2; c = Rand() % 3);
        op[i] = "XOA"[c];
    }
    op[N] = 0;
    fprintf(fin, "%s\n", op + 1);

    set<int> sm;
    for (int i = 1; i <= Qgen; i ++) {
        int m = Rand() >> 31 - K;
        if (Ty == "pc16") {
            for (; __builtin_popcount(m) > 16; m = Rand() >> 31 - K);
        } else {
            for (; sm.count(m) && sm.size() < 1 << K; m = Rand() >> 31 - K);
        }
        sm.insert(m);
        qm[i] = m;
        fprintf(fin, "%d\n", m);
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%02d-%02d.in > data/%02d-%02d.out", sid, pid, sid, pid);
    system(fn);

    sprintf(fn, "data/%02d-%02d.out", sid, pid);
    FILE *fout = fopen(fn, "r");
    for (int i = 1, j = 1; i <= Q; j ++) {
        if (j <= Qgen) {
            fscanf(fin, "%d", &qa[j]);
            if (!qa[j] || 100 <= j && j <= 102) continue;
            qm[i] = qm[j], qa[i] = qa[j], i ++;
        } else {
            qm[i] = Rand() >> 31 - K, i ++;
        }
    }
    fclose(fout);

    sprintf(fn, "data/%02d-%02d.in", sid, pid);
    fin = fopen(fn, "w");
    fprintf(fin, "%d %d %d\n", N, K, Q);
    fprintf(fin, "%s\n", op + 1);
    for (int i = 1; i <= Q; i ++) {
        fprintf(fin, "%d\n", qm[i]);
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%02d-%02d.in > data/%02d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(4, 5, 200);

    sid = 2, pid = 0;
    gen_one(20, 8, 20);

    sid = 3, pid = 0;
    gen_one(200, 16, 1);

    sid = 4, pid = 0;
    gen_one(200, 16, 200);

    sid = 5, pid = 0;
    gen_one(200, 30, 1, "pc16");

    sid = 6, pid = 0;
    gen_one(1000, 30, 1000, "noA");

    sid = 7, pid = 0;
    gen_one(50, 30, 50);

    sid = 8, pid = 0;
    gen_one(1000, 30, 1);

    sid = 9, pid = 0;
    gen_one(200, 30, 200);

    sid = 10, pid = 0;
    gen_one(1000, 30, 1000);

    return 0;
}