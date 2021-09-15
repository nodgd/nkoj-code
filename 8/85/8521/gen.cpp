#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 4096 + 5;

int P, N, a[MAX_N], b[MAX_N];

void gen_write() {
    static char fn[100];
    sprintf(fn, "data/%d.in", ++ P);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "cp spj_nkoj.cpp data/%d.ans", P);
    system(fn);
}
void gen1() {
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j], a[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        b[i] = b[j], b[j] = i;
    }
    gen_write();
}
void gen2() {
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j], a[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = i;
    }
    gen_write();
}
void gen3() {
    for (int i = 1; i <= N; i ++) {
        a[i] = i;
    }
    for (int i = 0, j = 0; i < N; i ++) {
        for (int k = N >> 1; (j ^= k) < k; k >>= 1);
        b[i + 1] = j + 1;
    }
    gen_write();
}
void gen4() {
    for (int i = 1; i <= N; i ++) {
        a[i] = i;
    }
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        b[i] = b[j], b[j] = i;
    }
    gen_write();
}

int main() {
    srand(12345);
    for (int i = 1; i < 1e9; i += rand());

    N = 512;
    gen1(), gen2(), gen3(), gen4(), gen4();

    N = 1024;
    gen1(), gen2(), gen3(), gen4(), gen4();
    
    N = 2048;
    gen1(), gen2(), gen3(), gen4(), gen4();

    N = 4096;
    gen1(), gen2(), gen3(), gen4(), gen4();

    return 0;
}