#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11021);
int pid;
char fn[1000];

void gen_one(int N, int Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    int Q = N;
    int A = 1 << 20;
    if (pid == 1) N -= Rand() % 10 + 1;
    if (pid == 2) Q -= Rand() % 10 + 1;
    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % A | 1;
        fprintf(f, "%d%c", x, i < N ? ' ' : '\n'); 
    }
    for (int i = 1; i <= Q; i ++) {
        int op = Rand() % 2 + 1;
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (Ty) {
            for (int j = 0, t; j < 5; j ++) {
                t = Rand() % N + 1;
                l = min(l, t);
                t = Rand() % N + 1;
                r = max(r, t);
            }
        }
        if (l > r) swap(l, r);
        int x = Rand() & 0xfffff & ~1;
        if (op == 1) {
            fprintf(f, "%d %d %d %d\n", op, l, r, x);
        } else {
            fprintf(f, "%d %d %d\n", op, l, r);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(200);
    gen_one(20000);
    gen_one(200000);
    gen_one(200000, 1);
    return 0;
}