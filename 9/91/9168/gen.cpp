#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

mt19937 Rand;

int main() {
    Rand.seed(0x919c);
    for (int pid = 1; pid <= 20; pid ++) {
        int N, M, D, P;

        N = 5 <= pid && pid <= 8 ? 24 :
            9 <= pid && pid <= 14 ? 500 :
            50000;
        if (pid == 5) N = 1;
        if (pid == 6 || pid == 9 || pid == 10 || pid == 15 || pid == 16) {
            N -= Rand() % (N / 10);
        }

        M = 10;
        if (pid != 14 && pid != 20) {
            for (; M > 1 && Rand() % 3 == 0; M --);
        }
        if (2 <= pid && pid <= 4) M = 1;

        D = 1000;
        D = Rand() % (D - M) + M + 1;
        if (pid == 1) D = Rand() % M + 1;

        P = Rand() % 2001 + 4000;


        static char fn[1000];
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d %d 0.%04d\n", N, M, D, P);
        fclose(f);

        sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
        int t = clock();
        system(fn);
        t = clock() - t;
        fprintf(stderr, "pid=%d, t=%d\n", pid, t);
    }
    return 0;
}