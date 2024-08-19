#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11207);
int sid, pid;
char fn[1000];

const int MAX_N = 2000 + 5;

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int U = max(max(max(max(Rand() % 9 + 2, Rand() % 9 + 2), Rand() % 9 + 2), Rand() % 9 + 2), Rand() % 9 + 2);
    int V = max(max(max(max(max(max(max(max(Rand() % 6 + 1, Rand() % 6 + 1), Rand() % 6 + 1), Rand() % 6 + 1), Rand() % 6 + 1), Rand() % 6 + 1), Rand() % 6 + 1), Rand() % 6 + 1), Rand() % 6 + 1);
    if (sid == 4) U = 2, V = 1;
    if (sid == 5) V = 1;
    int W = pow(U, V);

    fprintf(f, "%d %d %d\n", N, U, V);
    for (int i = 2, j; i <= N; i ++) {
        if (Ty == "rand") j = Rand() % (i - 1) + 1;
        if (Ty == "line") j = i - 1;
        if (Ty == "star") j = 1;
        if (Ty == "heap") j = i >> 1;
        fprintf(f, "%d%c", j, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int w = Rand() % W;
        if (sid == 6) w = Rand() % (W / U) * U;
        fprintf(f, "%d%c", w, i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(10, "rand");
    
    sid = 2, pid = 0;
    gen_one(150, "rand");

    sid = 3, pid = 0;
    gen_one(500, "rand");
    gen_one(500, "line");
    gen_one(500, "star");
    gen_one(500, "heap");

    sid = 4, pid = 0;
    gen_one(2000, "rand");
    gen_one(2000, "line");
    gen_one(2000, "star");

    sid = 5, pid = 0;
    gen_one(2000, "rand");
    gen_one(2000, "star");
    gen_one(2000, "heap");

    sid = 6, pid = 0;
    gen_one(2000, "rand");
    gen_one(2000, "line");
    gen_one(2000, "star");
    gen_one(2000, "heap");

    sid = 7, pid = 0;
    gen_one(2000, "rand");
    gen_one(2000, "line");
    gen_one(2000, "star");
    gen_one(2000, "heap");
}