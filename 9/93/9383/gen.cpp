#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9383);

int pid;
char fn[100];
FILE *f;
const int MAX_N = 500000 + 5;
int a[MAX_N], b[MAX_N], c[MAX_N];

void gen_one(int N) {
    int X = 1e9;
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % X + 1;
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = Rand() % X + 1;
        fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        c[i] = Rand() % X + 1;
        fprintf(f, "%d%c", c[i], i < N ? ' ' : '\n');
    }
    int k1 = Rand() % (N + 1);
    int k2 = Rand() % (N + 1);
    fprintf(f, "%d %d\n", k1, k2);
}
void gen_file(int N) {
    int T = 500000 / N;
    sprintf(fn, "data/%d.in", ++ pid);
    f = fopen(fn, "w");
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        gen_one(N);
    }
    fclose(f);
}

int main() {
    gen_file(5);
    gen_file(10);
    for (int i = 1; i <= 3; i ++) {
        gen_file(100000);
    }
    for (int i = 1; i <= 5; i ++) {
        gen_file(500000);
    }
    return 0;
}