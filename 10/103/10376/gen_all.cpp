#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x103d);
int pid;
char fn[1000];

const int MAX_N = 10000 + 5;

int N, M, Q;
int v[MAX_N];
struct Edge {
    int a, b, l, r;
} e[MAX_N];

void gen_one(int N_, int M_, int Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = Q = N_, M = M_;
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= N; i ++) {
        v[i] = Rand() % (M + 1);
    }
    for (int i = 1; i <= Q; i ++) {
        int a = Rand() % N + 1;
        int b = Rand() % N + 1;
        if (Ty == 1) {
            while ((a + b) % 2 == 0) {
                a = Rand() % N + 1;
                b = Rand() % N + 1;
            }
        }
        int l = v[a] + v[b], r = l;
        for (; l > 0 && Rand() % 5; l --);
        for (; r < M * 2 && Rand() % 5; r ++);
        e[i] = (Edge) {a, b, l, r};
    }
    shuffle(e + 1, e + 1 + Q, Rand);
    for (int i = 1; i <= Q; i ++) {
        fprintf(f, "%d %d %d %d\n", e[i].a, e[i].b, e[i].l, e[i].r);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(20, 2);
    gen_one(500, 2);
    gen_one(10000, 2);
    gen_one(10000, 100, 1);
    gen_one(10000, 100, 1);
    gen_one(10000, 100, 1);
    gen_one(10000, 100);
    gen_one(10000, 100);
    // gen_one(10000, 100);
    // gen_one(10000, 100);
    return 0;
}