#include <bits/stdc++.h>

using namespace std;

int a[1000000 + 5];

int main() {
    mt19937 Rand(0x90c0);

    for (int pid = 1; pid <= 2; pid ++) {
        int N = pid == 1 ? 6 : 1000;
        int K = pid == 1 ? 2 : 3;
        int A = pid == 1 ? 7 : 1000;
        int S = Rand() % (A + 1);
        
        static char fn[1000];
        sprintf(fn, "data/sample-%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d %d\n", N, K, S);
        for (int i = 1; i <= N; i ++) {
            if (i <= 10 || Rand() % 5 == 0) {
                a[i] = Rand() % A + 1;
            } else {
                do {
                    a[i] = S;
                    for (int k = 1; k < K; k ++) {
                        int j = Rand() % (i - 1) + 1;
                        a[i] ^= a[j];
                    }
                } while (!a[i]);
            }
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        fclose(f);

        sprintf(fn, "std.exe < data/sample-%d.in > data/sample-%d.ans", pid, pid);
        system(fn);
    }
    return 0;
}