#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11616 + 233);
int sid, pid;
char fn[1000];

const int MAX_N = 22 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int W = 5e7;
    int W_ = pid + 3 >> 2 & 1 ? W / 2 : W / 3;
    static int w[MAX_N], c[MAX_N];
    for (int i = 1; i <= N; i ++) {
        int k = Rand() % 3 + 2;
        w[i] = Rand() % (W / k) + 1;
        c[i] = Rand() % W + 1;
        if (pid % 4 == 0) {
            w[i] = W_ - Rand() % (W / 100);
            c[i] = c[1] - (Rand() % 10 == 0);
        }
    }

    fprintf(f, "%d %d\n", N, W);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", w[i], c[i]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1);
    gen_one(2);
    gen_one(8);
    gen_one(8);

    gen_one(9);
    gen_one(10);
    gen_one(10);
    gen_one(10);

    sid = 2;
    gen_one(14);
    gen_one(15);
    gen_one(16);
    gen_one(16);

    sid = 3;
    gen_one(18);
    gen_one(19);
    gen_one(20);
    gen_one(20);

    sid = 4;
    gen_one(21);
    gen_one(21);
    gen_one(21);
    gen_one(21);

    sid = 5;
    gen_one(22);
    gen_one(22);
    gen_one(22);
    gen_one(22);
}
