#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int T = 1; T <= 10; T ++) {
        int N = 40;
        int M = N * (N + 1) / 2;
        int K = (M - 1) * (T - 1) / 9 + 1;
        K = max(min(K, M), 1);
        static char buf[100];
        sprintf(buf, "data/data%d.in", T);
        FILE *f = fopen(buf, "w");
        fprintf(f, "%d %d\n", N, K);
        M = 10001;
        int ans = (rand() << 15 | rand()) % M;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1, x; j <= i; j ++) {
                do {
                    x = (rand() << 15 | rand()) % M;
                } while (0 && (i - j + 1) * j <= K && x < ans);
                fprintf(f, "%d%c", x, j < i ? ' ' : '\n');
            }
        }
        fclose(f);
    }
    return 0;
}