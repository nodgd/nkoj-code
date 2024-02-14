#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1085b);
int sid, pid;
char fn[1000];

const int MAX_N = 3000 + 5;

int N, a[MAX_N];

void gen_one(int N_, int A = 30) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    if (!sid) sprintf(fn, "seq%d.in", pid);
    FILE *f = fopen(fn, "w");

    int last_N = N;
    N = N_;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % (1 << A);
    }
    if (N == 3 || N == 4) {
        sort(a + 1, a + 1 + A);
        if (N == last_N) swap(a[2], a[3]);
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    if (!sid) sprintf(fn, "std.exe < seq%d.in > seq%d.ans", pid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1);
    gen_one(2);
    gen_one(3);
    gen_one(3);
    gen_one(4);
    gen_one(4);
    gen_one(20);
    gen_one(20);

    sid = 2, pid = 0;
    gen_one(100);
    gen_one(100);

    sid = 3, pid = 0;
    gen_one(1, 10);
    gen_one(2, 10);
    gen_one(3, 10);
    gen_one(3, 10);
    gen_one(4, 10);
    gen_one(4, 10);
    gen_one(3000, 10);
    gen_one(3000, 10);

    sid = 4, pid = 0;
    gen_one(3000);
    gen_one(3000);

    sid = 0, pid = 2;
    gen_one(100);
    gen_one(3000, 10);
    gen_one(3000);
    return 0;
}