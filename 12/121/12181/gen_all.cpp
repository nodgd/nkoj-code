#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xCF1797F);
int pid;
char fn[1000];

const int MAX_N = 400000 + 5;

void gen_one(int N, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    int M = N;
    static int p[MAX_N], fath[MAX_N];
    for (int i = 1; i <= N + M; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 1, j; i <= N + M; i ++) {
        if (Ty == 1) {
            j = i - 1;
        } else if (Ty == 2) {
            j = 1;
        } else if (Ty == 3) {
            j = i >> 1;
        } else if (Ty == 4) {
            j = i >> 1;
            if (i > N * 0.25) j = i - 1;
            if (i > N * 0.50) j = Rand() % 5 + 1;
            if (i > N * 0.75) j = Rand() % (i - 1) + 1;
        }
        fath[p[i]] = p[j];
    }

    fprintf(fin, "%d\n", N);
    for (int i = 2; i <= N; i ++) {
        fprintf(fin, "%d %d\n", p[i], fath[p[i]]);
    }
    fprintf(fin, "%d\n", M);
    for (int i = N + 1; i <= N + M; i ++) {
        fprintf(fin, "%d\n", fath[p[i]]);
    }

    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2e3, 4);
    gen_one(2e5, 1);
    gen_one(2e5, 2);
    gen_one(2e5, 3);
    gen_one(2e5, 4);
    return 0;
}