#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
int pid;
char fn[1000];

const int MAX_N = 80 + 5;

int N, L, R;
int a[MAX_N], b[MAX_N];

void gen(int N_) {
    N = N_;
    if (Rand() & 1) N --;
    do {
        L = Rand() % N + 1;
        R = Rand() % N + 1;
    } while (L >= R);
    int V = 1 << 20;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % (V - 1) + 1;
    }
    if (Rand() & 1) V = 1 << 10;
    for (int i = 1; i <= N; i ++) {
        b[i] = Rand() % V;
    }
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d %d\n", N, L, R);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
    }
    fclose(f);
}

int main() {
    for (int i = 1; i <= 5; i ++) gen(10);
    for (int i = 1; i <= 5; i ++) gen(15);
    for (int i = 1; i <= 10; i ++) gen(80);
    return 0;
}