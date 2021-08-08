#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    for (int P = 1; P <= 10; P ++) {
        int T, N, M, K;
        T = P == 8 ? 1 : 1000;
        N = P == 1 ? 16 : P <= 5 ? 50 : 500;
        M = P == 1 ? 30 : P <= 5 ? 100 : 1000;
        K = P == 2 || P == 3 || P == 6 || P == 7 ? 0 : 
            P <= 5 ? 50 : 500;
        set<int> nmk;

        static char fn[100];
        sprintf(fn, "data/data%d.in", P);
        FILE *f = fopen(fn, "w");

        fprintf(f, "%d\n", T);
        for (int i = 1; i <= T; i ++) {
            int n, m, k;
            while (1) {
                n = rand() % N + 1;
                m = rand() % M + 1;
                k = rand() % (K + 1);
                if (nmk.count(n << 20 | m << 10 | k)) continue;
                if (k < m && m <= n + k) break;
            }
            nmk.insert(n << 20 | m << 10 | k);
            fprintf(f, "%d %d %d\n", n, m, k);
        }
        fclose(f);

        sprintf(fn, "std.exe < data/data%d.in > data/data%d.ans", P, P);
        system(fn);
    }
    return 0;
}