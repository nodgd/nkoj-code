#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x102a);
int pid;
char fn[1000];

const int MAX_M = 500 + 5;

int N, M, K;
int a[MAX_M];

void gen_one(int N_, int M_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_;
    set<int> sa;
    for (int i = 1; i <= M; i ++) {
        do {
            a[i] = Rand() % N + 1;
            if (pid == 9) a[i] = Rand() % 10000 + 1;
        } while (sa.count(a[i]));
        if (i >= M - 1) {
            do {
                a[i] = a[Rand() % (i - 1) + 1] + 1;
            } while (a[i] > N || sa.count(a[i]));
        }
        sa.insert(a[i]);
    }
    K = a[Rand() % M + 1];
    // sort(a + 1, a + 1 + M);

    fprintf(f, "%d %d %d\n", N, M, K);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


int main() {
    gen_one(20, 16);

    gen_one(500, 15);
    gen_one(1000, 20);

    gen_one(1e6 - Rand() % 100000, 60);
    gen_one(1e6 - Rand() % 100000, 80);
    gen_one(1e6, 100);

    gen_one(1e9 - Rand() % 10000000, 300);
    gen_one(1e9 - Rand() % 1000000, 400);
    gen_one(1e9, 500);
    gen_one(1e9, 500);

    pid = 100;
    gen_one(1e6, 100);
    gen_one(1e9 - Rand() % 100000, 500 - Rand() % 50);
    return 0;
}