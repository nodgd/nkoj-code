#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
int a[1005], b[1005], c[1005];
char fn[1005];

int main() {
    Rand.seed(0x90a);

    for (int pid = 1; pid <= 20; pid ++) {
        int T = 5;
        int N = pid <= 5 ? 10 + pid : 980 + pid;
        int A = pid <= 5 || pid >= 11 ? 10000 : 100;
        int B = max(2 * A / N, 10);
        int C = 2e6;
        int P;
        
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", T);
        for (int t = 1; t <= T; t ++) {
            fprintf(f, "\n");
            P = Rand() % (A + 1);
            if (pid >= 11 && pid <= 14 && t == 1) {
                P = Rand() % 10 + 1;
            }
            if (pid >= 11 && pid <= 14 && t == 2) {
                B /= 2;
                P = B * N;
            }
            for (int i = 1; i <= N; i ++) {
                a[i] = Rand() % (B + 1);
                b[i] = Rand() % (B + 1);
                if (pid >= 11 && pid <= 14 && t == 1) {
                    a[i] += B, b[i] += B;
                }
                if (a[i] > b[i]) swap(a[i], b[i]);
                c[i] = Rand() % (C + 1);
                if (pid >= 11 && pid <= 14) c[i] = 0;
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
            if (t == T - 1) B = A;
        }
        fclose(f);

        sprintf(fn, "std1.exe < data/%d.in > data/%d.ans", pid, pid);
        system(fn);
        // sprintf(fn, "std2.exe < data/%d.in > data/%d.out", pid, pid);
        // system(fn);
        // sprintf(fn, "fc data\\%d.ans data\\%d.out", pid, pid);
        // system(fn);
    }
    return 0;
}