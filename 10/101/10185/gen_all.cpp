#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1019a);
int pid;
char fn[1000];

const int MAX_N = 300000 + 5;

int N, M;
int fath[MAX_N], p[MAX_N];
pair<int,int> e[MAX_N];

void gen_one(int N_, int M_, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_;
    fprintf(f, "%d %d\n", N, M);
    for (int i = 2; i <= N; i ++) {
        int j = i - 1;
        if (i > N * 0.25) j = i - 1 - Rand() % 10;
        if (i > N * 0.50) j = Rand() % (i - 1) + 1;
        if (i > N * 0.75) j = N / 2 + Rand() % 5;
        if (Ty == "line") j = i - 1;
        if (Ty == "rand") j = Rand() % (i - 1) + 1;
        fprintf(f, "%d %d\n", j, i);
    }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        do {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
        } while (x == y);
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1000, 1000, ""); 
    gen_one(300000, 300000, "line");
    gen_one(300000, 300000, "rand");
    gen_one(300000, 300000, "");

    pid = 100;
    gen_one(6, 4, "rand");
    gen_one(1000, 1000, "rand");
    gen_one(300000, 300000, "");
    return 0;
}