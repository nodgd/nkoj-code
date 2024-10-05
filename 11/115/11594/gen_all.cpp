#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11593);
int pid;
char fn[1000];

void gen_one(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    int T = 1e5 / N_;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = N_;
        int L = 1e9;
        int Q = N_ * 10;
        for (; tid > 1 && Rand() % 5 == 0 && N > 1; N --);
        for (; tid > 1 && Rand() % 2 == 0 && Q > 1; Q --);
        if (tid > 1 && Rand() % 2) L = Rand() % (int)1e9 + 1;
        L = max(max(L, 2), Q);

        fprintf(f, "%d %d\n", N, L);
        for (int i = 1; i <= N; i ++) {
            int x, y;
            do {
                x = Rand() % L;
                y = Rand() % L;
            } while (x == y);
            fprintf(f, "%d %d\n", x, y);
        }
        fprintf(f, "%d\n", Q);
        set<int> sx;
        for (int i = 1; i <= Q; i ++) {
            int x;
            do {
                x = Rand() % L;
            } while (sx.count(x));
            sx.insert(x);
            fprintf(f, "%d\n", x);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(1e3);
    gen_one(1e5);
    return 0;
}