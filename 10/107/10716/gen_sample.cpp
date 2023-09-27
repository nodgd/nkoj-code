#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x107D);
char fn[1000];

const int MAX_N = 50000 + 5;

void gen_one(string fp, int N, int Q, int A) {
    sprintf(fn, "%s.in", fp.c_str());
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % (A + 1);
        fprintf(f, "%d%c", a, i < N ? ' ' : '\n');
    }
    fprintf(f, "%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (l > r) swap(l, r);
        if ((r - l + 1) % 2 == 0) {
            r < N ? ++ r : -- l;
        }
        fprintf(f, "%d %d\n", l, r);
    }
    fclose(f);
    sprintf(fn, "std.exe < %s.in > %s.ans", fp.c_str(), fp.c_str());
    system(fn);
}

int main() {
    gen_one("math2", 1000, 1000, 1);
    gen_one("math3", 1000, 1000, 1e9);
    gen_one("math4", 50000, 100000, 1);
    gen_one("math5", 50000, 100000, 1e9);
    return 0;
}