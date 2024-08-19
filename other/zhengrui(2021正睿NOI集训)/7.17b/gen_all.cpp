#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x717b);
int pid;
char fn[1000];

void gen_one(int N_, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int N = N_;
    int M = N_;
    int Q = N_;
    int X = 1e9;
    if (pid == 2) N -= Rand() % 10;
    if (pid == 3) M -= Rand() % 10;
    if (pid == 4) Q -= Rand() % 10;

    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= M; i ++) {
        int op = Rand() % 100;
        int x, y, l, r;
        if (i <= M * 0.25) {
            op = op < 80 ? 1 : op < 90 ? 2 : 3;
        } else if (i <= M * 0.5) {
            op = op < 80 ? 2 : op < 90 ? 1 : 3;
        } else if (i <= M * 0.75) {
            op = op < 80 ? 3 : op < 90 ? 1 : 2;
        } else {
            op = op < 20 ? 2 : op < 60 ? 1 : 3;
        }
        
        if (op == 1) {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x == y);
            fprintf(f, "1 %d %d\n", x, y);
        } else if (op == 2) {
            do {
                l = max(Rand() % N, Rand() % N) + 1;
                r = min(Rand() % N, Rand() % N) + 1;
            } while (l >= r);
            x = Rand() % X + 1;
            fprintf(f, "2 %d %d %d\n", l, r, x);
        } else {
            x = Rand() % N + 1;
            fprintf(f, "3 %d\n", x);
        }
    }
    for (int i = 1; i <= Q; i ++) {
        int l = Rand() % M + 1;
        int r = Rand() % M + 1;
        if (l > r) swap(l, r);
        fprintf(f, "%d %d\n", l, r);
    }

    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e3);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);

    gen_one(1e6, "no1");
    gen_one(1e6, "no1");
    gen_one(1e6, "no2");
    gen_one(1e6, "no2");

    gen_one(1e6);
    gen_one(1e6);
}