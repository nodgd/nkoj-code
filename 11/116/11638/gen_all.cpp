#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11638);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int T, a[MAX_N], b[MAX_N];
    T = 200000 / (N * M);

    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int bn = Rand() % 10 + 1;
        int bk = Rand() % bn + 1;
        for (int i = 1; i <= M; i ++) {
            for (int j = 1; j <= bn; j ++) {
                b[j] = Rand() % N + 1;
            }
            nth_element(b + 1, b + bk, b + 1 + bn);
            a[i] = b[bk];
        }
        fprintf(f, "%d %d\n", N, M);
        for (int i = 1; i <= M; i ++) {
            fprintf(f, "%d%c", a[i], i < M ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10, 10);
    gen_one(100, 100);
    gen_one(2, 100000);
    gen_one(20, 10000);
    gen_one(200, 1000);
    gen_one(1000, 200);
    gen_one(10000, 20);
    gen_one(50000, 4);
    gen_one(100000, 2);
    return 0;
}