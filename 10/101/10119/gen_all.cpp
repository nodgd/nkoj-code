#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1782e);
int pid;
char fn[100];

const int MAX_N = 200000 + 5;
const int D = 1e9;

void gen_one(int N) {
    int T = 200000 / N;
    T = min(T, 10000);
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        fprintf(f, "%d\n", N);
        int ty = Rand() % 5;
        for (int i = 1; i <= N; i ++) {
            int u, d, l, r;
            u = Rand() % 2 + 1;
            d = Rand() % 2 + 1;
            if (ty && Rand() % 10) d = u;
            if (u > d) swap(u, d);
            l = Rand() % D + 1;
            r = Rand() % D + 1;
            if (l > r) swap(l, r);
            fprintf(f, "%d %d %d %d\n", u, l, d, r);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);

}


int main() {
    gen_one(5);
    gen_one(8);
    gen_one(20);
    gen_one(50);
    gen_one(100);
    for (int i = 1; i <= 5; i ++) {
        gen_one(2e5);
    }
    return 0;
}
