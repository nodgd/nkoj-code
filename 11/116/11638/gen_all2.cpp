#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11638);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N_, int M_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static int T, N, M, a[MAX_N], b[MAX_N];
    if (sid <= 4) T = 10;
    else T = 200000 / (N_ * M_);

    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        if (sid == 1) {
            do {
                N = Rand() % 20 + 1;
                M = Rand() % 20 + 1;
            } while (N * M > 20);
        } else if (sid == 2 || sid == 3) {
            N = 2;
            M = Rand() % 1000 + 1;
            if (sid == 3) swap(N, M);
        } else if (sid == 4) {
            N = M = 10;
        } else {
            N = N_, M = M_;
        }

        int bn = Rand() % 10 + 1;
        int bk = Rand() % bn + 1;
        for (int i = 1; i <= M; i ++) {
            for (int j = 1; j <= bn; j ++) {
                b[j] = Rand() % N + 1;
                if (sid == 5) b[j] = Rand() % 2 + 1;
            }
            nth_element(b + 1, b + bk, b + 1 + bn);
            a[i] = b[bk];
            if (sid == 2 && (tid == 2 || tid == 3)) a[i] = 1;
        }
        if (sid == 2 && tid == 2) a[Rand() % M + 1] = 2;
        fprintf(f, "%d %d\n", N, M);
        for (int i = 1; i <= M; i ++) {
            fprintf(f, "%d%c", a[i], i < M ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(0, 0);
    gen_one(0, 0);
    gen_one(0, 0);
    gen_one(0, 0);
    
    sid = 2, pid = 0;
    gen_one(0, 0);
    gen_one(0, 0);
    gen_one(0, 0);
    gen_one(0, 0);

    sid = 3, pid = 0;
    gen_one(0, 0);
    gen_one(0, 0);
    gen_one(0, 0);
    gen_one(0, 0);

    sid = 4, pid = 0;
    gen_one(10, 10);
    gen_one(10, 10);
    gen_one(10, 10);
    gen_one(10, 10);
    
    sid = 5, pid = 0;
    gen_one(10, 10);
    gen_one(100, 100);
    gen_one(2, 100000);
    gen_one(20, 10000);
    gen_one(10000, 20);
    gen_one(100000, 2);

    sid = 6, pid = 0;
    gen_one(10, 10);
    gen_one(100, 100);
    gen_one(4, 50000);
    gen_one(2, 100000);
    gen_one(20, 10000);
    gen_one(200, 1000);
    gen_one(1000, 200);
    gen_one(10000, 20);
    gen_one(50000, 4);
    gen_one(100000, 2);

    return 0;
}