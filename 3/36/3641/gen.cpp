#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 20 | 5;

mt19937 Rand;
int N, fath[MAX_N], ex[MAX_N << 1], ey[MAX_N << 1], p[MAX_N];

void gen_write() {
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    static char fn[100];
    static int pid;
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int x = i, y = fath[i];
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    fclose(f);
}

void gen_line() {
    for (int i = 2; i <= N; i ++) {
        fath[i] = i - 1;
    }
    gen_write();
}
void gen_star() {
    for (int i = 2; i <= N; i ++) {
        fath[i] = 1;
    }
    gen_write();
}
void gen_binary() {
    for (int i = 2; i <= N; i ++) {
        fath[i] = i >> 1;
    }
    gen_write();
}
void gen_mix() {
    for (int i = 2; i <= N; i ++) {
        fath[i] = i >> 1;
        if (i > N * 0.25) fath[i] = i - 1;
        if (i > N * 0.50) fath[i] = Rand() % 5 + 1;
        if (i > N * 0.75) fath[i] = Rand() % (i - 1) + 1;
    }
    gen_write();
}

int main() {
    Rand.seed(36413641);
    vector<int> N_({1, 2, 3, 100, 256, 100000, 1 << 18, 1 << 19, 1 << 20});
    for (int n: N_) {
        N = n;
        gen_line();
        if (n <= 3) continue;
        gen_star();
        gen_binary();
        gen_mix();
    }
    return 0;
}