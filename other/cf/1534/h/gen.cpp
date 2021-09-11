#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int P;
int N, f[MAX_N];

void gen_write() {
    static char fn[100];
    static int p[MAX_N];
    sprintf(fn, "%d.in", ++ P);
    FILE *fo = fopen(fn, "w");
    for (int i = 1; i <= N; i ++) p[i] = i;
    for (int i = 1; i <= 3; i ++) random_shuffle(p + 1, p + 1 + N);
    fprintf(fo, "%d\n", N);
    for (int i = 2; i <= N; i ++) {
        assert(1 <= f[i] && f[i] <= i - 1);
        fprintf(fo, "%d %d\n", p[i], p[f[i]]);
    }
    fclose(fo);
}
void gen_chain(int N_) {
    N = N_;
    for (int i = 2; i <= N; i ++) f[i] = i - 1;
    gen_write();
}
void gen_star(int N_) {
    N = N_;
    for (int i = 2; i <= N; i ++) f[i] = 1;
    gen_write();
}
void gen_heap(int N_) {
    N = N_;
    for (int i = 2; i <= N; i ++) f[i] = i >> 1;
    gen_write();
}
void gen_heap3(int N_) {
    N = N_;
    for (int i = 2; i <= N; i ++) f[i] = (i + 1) / 3;
    gen_write();
}
void gen_high(int N_) {
    N = N_;
    for (int i = 2; i <= N; i ++) f[i] = max(1, i - 1 - rand() % 10);
    gen_write();
}
void gen_rand(int N_) {
    N = N_;
    for (int i = 2; i <= N; i ++) f[i] = (rand() << 15 | rand()) % (i - 1) + 1;
    gen_write();
}
void gen_hair(int N_) {
    N = N_;
    for (int i = 2; i <= N; i ++) {
        if (rand() % 5 == 0) f[i] = (rand() << 15 | rand()) % (i - 1) + 1;
        else f[i] = i - 1;
    }
    gen_write();
}
void gen_mix(int N_) {
    N = N_;
    for (int i = 2; i <= N; i ++) {
        f[i] = i >> 1;
        if (i > N * 0.25) f[i] = i - 1;
        if (i > N * 0.50) f[i] = rand() % 5 + 1;
        if (i > N * 0.75) f[i] = (rand() << 15 | rand()) % (i - 1) + 1;
    }
    gen_write();
}

int main() {
    srand(12345);
    for (int i = 0; i < 1e9; i += rand());

    for (int n: vector<int>({20, 200, 2000, 20000, 100000})) {
        gen_chain(n);
        gen_star(n);
        gen_heap(n);
        gen_heap3(n);
        gen_hair(n);
        gen_high(n);
        gen_rand(n);
        gen_mix(n);
    }

    return 0;
}