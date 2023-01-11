#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x101a00);
int pid;
char fn[100];

const int MAX_N = 100000 + 5;

int T, N, M;
int a[MAX_N], b[MAX_N], c[MAX_N];


void gen_one(int N_, int ty = 100) {
    N = N_;
    int V = 1e9;

    M = N / 3;
    if (ty == 2) M = N * 0.7;
    set<int> sb;
    for (int i = 1; i <= M; i ++) {
        do {
            b[i] = Rand() % (V + 1);
        } while (sb.count(b[i]));
        c[i] = 0;
        sb.insert(b[i]);
    }
    for (int i = 1, j; i <= N; i ++) {
        do {
            j = Rand() % M + 1;
            for (; Rand() % 3; j -= j & -j);
        } while (!j || c[j] == ty);
        c[j] ++, a[i] = b[j];
    }
    shuffle(a + 1, a + 1 + N, Rand);

    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "my-2.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2e2);
    gen_one(2e3);
    gen_one(2e3);
    gen_one(1e5, 2);
    gen_one(1e5, 2);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);
    return 0;
}