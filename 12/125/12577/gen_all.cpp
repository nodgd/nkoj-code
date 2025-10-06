#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x125a);
int pid;
char fn[1000];

void gen_one(int n, int q, int A, int B) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    fprintf(fin, "%d %d\n", n, q);
    for (int i = 1; i <= n; i++) {
        int a = Rand() % (A << 1 | 1) - A;
        int b = Rand() % (B << 1 | 1) - B;
        fprintf(fin, "%d %d\n", a, b);
    }
    for (int i = 1; i <= q; i++) {
        int L = rand() % (n - 1) + 2;
        int l = rand() % (n - L + 1) + 1;
        fprintf(fin, "%d %d\n", l, l + L - 1);
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    auto gen_subtask = [&] (int n, int q, int l, int r) {
        for (int i = l; i <= r; i ++) {
            int a = 1e9, b = 1e9;
            if (i != l && i != r) a = b = 1e6;
            if (i > l + r >> 1) b = 0;
            gen_one(n, q, a, b);
        }
    };
    gen_subtask(2e3, 2e3, 1, 2);
    gen_subtask(2e4, 2e4, 3, 8);
    gen_subtask(2e5, 2e5, 9, 14);
    gen_subtask(2e3, 1e6, 15, 16);
    gen_subtask(1e6, 1e1, 17, 19);
    gen_subtask(1e6, 1e6, 20, 25);
    return 0;
}