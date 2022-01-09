#include <bits/stdc++.h>

using namespace std;

int a[1000000 + 5];

int main() {
    mt19937 Rand(0x90c);

    for (int pid = 1; pid <= 10; pid ++) {
        int N = pid <= 1 ? 40 : pid <= 5 ? 1000 : 1000000;
        int K = pid == 2 ? 2 : pid == 3 ? 3 : 4;
        int A = pid == 3 || pid == 4 ? 1000 : 50000;
        int S = Rand() % (A + 1);
        
        static char fn[1000];
        sprintf(fn, "data/%d.in", pid);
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
                } while (!a[i] || a[i] > A);
            }
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        fclose(f);

        sprintf(fn, "std.exe < data/%d.in > data/%d.ans", pid, pid);
        int t = clock();
        system(fn);
        printf("pid=%d, clock=%d\n", pid, clock() - t);
    }
    return 0;
}