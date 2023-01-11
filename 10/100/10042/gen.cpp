#include <bits/stdc++.h>

using namespace std;

int sid, pid;
char fn[100];
mt19937 Rand(10042);

const int MAX_N = 100000 + 5;

int N, Q, T, A;
int a[MAX_N];

void gen_one(int N_, int Q_ ,int T) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, Q = Q_;
    int A = 10000;
    fprintf(f, "%d %d %d\n", N, Q, T);
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (l > r) swap(l, r);
        fprintf(f, "%d %d\n", l, r);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(8, 8, 1);
    gen_one(8, 8, 2);
    gen_one(8, 8, 3);

    sid = 2, pid = 0;
    gen_one(100000, 1, 1);
    gen_one(100000, 1, 2);
    gen_one(100000, 1, 3);

    sid = 3, pid = 0;
    gen_one(50000, 50000, 1);
    gen_one(50000, 50000, 2);

    sid = 4, pid = 0;
    gen_one(100000, 100000, 2);
    gen_one(100000, 100000, 3);

    return 0;
}