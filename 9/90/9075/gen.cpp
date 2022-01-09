#include <bits/stdc++.h>

using namespace std;

int main() {
    mt19937 Rand(0x90b);
    for (int pid = 1; pid <= 12; pid ++) {
        int N;
        N = pid == 1 ? 18 :
            pid <= 3 ? 200 :
            pid <= 5 ? 2000 :
            pid <= 10 ? 100000 :
            pid == 11 ? 8 :
            pid == 12 ? 200 :
            -1;
        int P = 998244353;

        static char fn[100];
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            int p = Rand() % (P - 1) + 1;
            int a = Rand() % P;
            int b = Rand() % (P - 1) + 1;
            if (pid <= 10) {
                if (i == (int)(N * 0.3)) p = 0;
                if (i == (int)(N * 0.6)) p = 1;
            } else if (pid == 11) {
                a = Rand() % 5 + 1;
                b = Rand() % 5 + 2;
            }
            fprintf(f, "%d %d %d\n", p, a, b);
        }
        fclose(f);

        sprintf(fn, "std.exe < data/%d.in > data/%d.ans", pid, pid);
        int t = clock();
        system(fn);
        printf("pid=%d, clock=%d\n", pid, clock() - t);
    }
    return 0;
}