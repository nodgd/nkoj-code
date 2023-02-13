#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x9738);
int pid;
char fn[100];

const int MAX_N = 200000 + 5;

int N, Q, V;
int a[MAX_N];



void gen_one(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    N = N_, Q = N_;
    if (N < 200000) {
        (pid & 1 ? N : Q) -= Rand() % 10;
    }

    for (int i = 1; i <= N; i ++) {
        a[i] = i;
    }
    for (int i = 1; i <= 100; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = l + N / 20 + Rand() % (N / 20);
        } while (r > N);
        shuffle(a + l, a + r + 1, Rand);
    }
    for (int i = 1; i <= 100; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = l + N / 5 + Rand() % (N / 5);
        } while (r > N);
        reverse(a + l, a + r + 1);
    }

    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        int x = Rand() % N + 1;
        int y = Rand() % N + 1;
        if (l > r) swap(l, r);
        if (x > y) swap(x, y);
        if (i <= 10) {
            l = 1 + Rand() % 10;
            r = N - Rand() % 10;
        }
        if (6 <= i && i <= 15) {
            x = 1 + Rand() % 10;
            y = N - Rand() % 10;
        }
        fprintf(f, "%d %d %d %d\n", l, r, x, y);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(500);
    gen_one(4000);
    gen_one(30000);
    gen_one(120000);
    gen_one(200000);
    return 0;
}