#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1082b);
int pid;
char fn[1000];

const int MAX_N = 20 + 5;

void gen_one(int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int a[MAX_N], g[MAX_N];
    if (M == 3000) M -= Rand() % (M / 20);
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % N + 1;
    }
    if (pid == 18) {
        for (int i = 1, mx = 1; i <= N; i ++) {
            a[i] = mx + 1;
            if (i == 4 || i == 16) a[i] = Rand() % mx + 1;
            mx = max(mx, a[i]);
        }
    }
    if (pid == 19) {
        for (int i = 1, mx = 1; i <= N; i ++) {
            a[i] = mx + 1;
            if (i == 12) a[i] = Rand() % mx + 1;
            mx = max(mx, a[i]);
        }
    }
    if (pid == 20) {
        for (int i = 1; i <= N; i ++) a[i] = i;
    }
    for (int i = 1; i <= N; i ++) {
        g[i] = 0;
        for (int j = 0; j < i; j ++) {
            if (a[j] < a[i] && g[i] <= g[j]) {
                g[i] = g[j] + 1;
            }
        }
    }

    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", g[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, 8);
    gen_one(6, 8);
    gen_one(7, 8);
    gen_one(8, 8);

    gen_one(12, 20);
    gen_one(14, 20);
    gen_one(16, 20);
    gen_one(18, 20);
    gen_one(19, 20);
    gen_one(20, 20);

    gen_one(20, 3000);
    gen_one(20, 3000);
    gen_one(20, 3000);
    gen_one(20, 3000);
    gen_one(20, 3000);

    gen_one(20, 3000);
    gen_one(20, 3000);
    gen_one(20, 3000);
    gen_one(20, 3000);
    gen_one(20, 3000);
}