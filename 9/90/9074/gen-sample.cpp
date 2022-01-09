#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
int a[1005], b[1005], c[1005];
char fn[1005];

int main() {
    Rand.seed(0x90a3);

    for (int pid = 1; pid <= 2; pid ++) {
        int T = 2;
        int N = pid == 1 ? 5 : 15;
        int A = pid == 1 ? 5 : 100;
        int B = max(2 * A / N, 10);
        int C = pid == 1 ? 5 : 2e6;
        int P;
        
        sprintf(fn, "data/linear%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", T);
        for (int t = 1; t <= T; t ++) {
            fprintf(f, "\n");
            P = Rand() % (A * N + 1);
            for (int i = 1; i <= N; i ++) {
                a[i] = Rand() % (B + 1);
                b[i] = Rand() % (B + 1);
                if (a[i] > b[i]) swap(a[i], b[i]);
                c[i] = Rand() % (C + 1);
            }

            fprintf(f, "%d %d\n", N, P);
            for (int i = 1; i <= N; i ++) {
                fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
            }
            for (int i = 1; i <= N; i ++) {
                fprintf(f, "%d%c", b[i], i < N ? ' ' : '\n');
            }
            for (int i = 1; i <= N; i ++) {
                fprintf(f, "%d%c", c[i], i < N ? ' ' : '\n');
            }
        }
        fclose(f);

        sprintf(fn, "std1.exe < data/linear%d.in > data/linear%d.ans", pid, pid);
        system(fn);
    }
    return 0;
}