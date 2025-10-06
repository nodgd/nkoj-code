#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12230);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    static int a[MAX_N];
    int T = 200000 / N, K;
    fprintf(fin, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        if (N <= 200) K = Rand() % N + 1;
        else K = Rand() % (N / (Rand() % 10 + 1)) + 1;
        fprintf(fin, "%d %d\n", N, K);
        for (int i = 1; i <= N; i ++) {
            int r = i;
            r *= Rand() % 100 + 50;
            r /= Rand() % 100 + 50;
            r = max(r, 1);
            a[i] = Rand() % r + 1;
        }
        sort(a + 1, a + 1 + N);
        for (int i = 1; i <= N; i ++) {
            fprintf(fin, "%d%c", a[i], i < N ? ' ' : '\n');
        }
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


int main() {
    gen_one(10);
    gen_one(200);
    gen_one(5000);
    gen_one(200000);
}