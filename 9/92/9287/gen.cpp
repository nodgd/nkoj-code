#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x9287);
char fn[1000];
int N, M;


int main() {
    for (int pid = 1; pid <= 3; pid ++) {
        sprintf(fn, "%d.in", pid);
        FILE *f = fopen(fn, "w");

        N = 1e6, M = 2e6;
        if (pid == 1) N = 100, M = 200;
        fprintf(f, "%d %d\n", N, M);
        double p = pid == 1 ? 0.5 : 1.0 / 3 * (pid - 1);
        for (int i = 1; i <= N; i ++) {
            int x = Rand() * 1.0 / Rand.max() >= p;
            fprintf(f, "%d", x);
        }
        fprintf(f, "\n");
        for (int i = 1; i <= M; i ++) {
            int op = Rand() % 2;
            if (op == 0) {
                int l = Rand() % N + 1;
                int r = Rand() % N + 1;
                if (l > r) swap(l, r);
                int x = Rand() * 1.0 / Rand.max() >= p;
                fprintf(f, "%d %d %d %d\n", op, l, r, x);
            } else {
                int a = Rand() % N + 1;
                int b = Rand() % N + 1;
                for (; Rand() % 3 == 0; b >>= 1);
                if (Rand() & 1) b = N - b;
                fprintf(f, "%d %d %d\n", op, a, b);
            }
        }
        fclose(f);
    }
    return 0;
}