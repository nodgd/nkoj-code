#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12317);
int sid, pid;
char fn[1000];

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    int A = 1e9;
    fprintf(fin, "%d\n", N);
    for (int i = 1, a; i <= N; i ++) {
        if (pid & 1) {
            a = Rand() % A + 1;
        } else {
            a = A - Rand() % (A / 5);
        }
        fprintf(fin, "%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 2, j; i <= N + 1; i ++) {
        if (Ty == "line") {
            j = i - 1;
        } else if (Ty == "TTTT") {
            j = i - 1 - i % 2;
        } else if (Ty == "++++") {
            j = i - 1 - (i + 1) % 3;
        } else if (Ty == "rand") {
            j = Rand() % (i - 1) + 1;
        } else if (Ty == "heap") {
            j = i >> 1;
        } else if (Ty == "high") {
            j = i - 1 - Rand() % 5;
        } else if (Ty == "---+") {
            j = i <= N / 2 ? 1 : i - 1;
        } else if (Ty == "+--+") {
            j = i <= N / 3 ? 1 : i <= N / 3 * 2 ? i - 1 : N / 3 * 2;
        } else if (Ty == "zhua") {
            j = i % 10 == 1 ? 1 : i - 1;
        }
        j = max(min(j, i - 1), 1);
        fprintf(fin, "%d %d\n", j, i);
    }
    
    fclose(fin);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    int n;

    sid = 1, pid = 0;
    n = 8;
    gen_one(n, "line");
    gen_one(n, "TTTT");
    gen_one(n, "++++");
    gen_one(n, "rand");
    gen_one(n, "heap");
    gen_one(n, "high");

    sid = 2, pid = 0;
    n = 15;
    gen_one(n, "line");
    gen_one(n, "TTTT");
    gen_one(n, "++++");
    gen_one(n, "rand");
    gen_one(n, "heap");
    gen_one(n, "high");

    sid = 5, pid = 0;
    n = 80;
    gen_one(n, "line");
    gen_one(n, "TTTT");
    gen_one(n, "++++");
    gen_one(n, "rand");
    gen_one(n, "heap");
    gen_one(n, "high");
    gen_one(n, "---+");
    gen_one(n, "+--+");
    gen_one(n, "zhua");

    sid = 6, pid = 0;
    n = 150;
    gen_one(n, "line");
    gen_one(n, "TTTT");
    gen_one(n, "++++");
    gen_one(n, "rand");
    gen_one(n, "heap");
    gen_one(n, "high");
    gen_one(n, "---+");
    gen_one(n, "+--+");
    gen_one(n, "zhua");


}