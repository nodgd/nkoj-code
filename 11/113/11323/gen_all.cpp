#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11322);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N, int Q, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int A = 1e9;
    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= N * 2; i ++) {
        int a = Rand() % (A + 1);
        if (Ty == "ax1") a = 1;
        fprintf(f, "%d%c", a, i < N ? ' ' : '\n');
    }
    static char s[MAX_N];
    for (int i = 1; i <= N * 2; i ++) {
        if (i <= N * 0.6) {
            s[i] = Rand() % 10 ? '(' : ')';
        } else if (i <= N * 1.0) {
            s[i] = s[i - 1] ^ (Rand() % 10 == 0);
        } else if (i <= N * 1.6) {
            s[i] = Rand() % 10 ? ')' : '(';
        } else {
            s[i] = Rand() % 2 ? '(' : ')';
        }
        if (Ty == "rand") s[i] = Rand() % 2 ? '(' : ')';
    }
    fprintf(f, "%s\n", s + 1);
    for (int i = 1; i <= Q; i ++) {
        int j = Rand() % (N * 2) + 1;
        int x = Rand() % (A + 1);
        if (Ty == "ax1") x = 1;
        fprintf(f, "%d %d\n", j, x);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(100, 100);
    gen_one(1000, 1000, "rand");
    gen_one(1000, 1000);
    gen_one(1e5, 5e5, "ax1");
    gen_one(1e5, 1e5);
    gen_one(1e5, 5e5);
    return 0;
}