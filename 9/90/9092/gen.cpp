#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
char fn[100];

int main() {
    mt19937 Rand(0x909e909e);
    for (int pid = 1; pid <= 10; pid ++) {
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");

        int N = 3 <= pid && pid <= 5 ? 50 : 200;
        if (pid <= 7) N -= Rand() % (N / 10);
        int M = pid <= 2 ? 0 : pid == 6 || pid == 7 ? 20 : 100000;
        M = min(M, N * N * N * N);
        fprintf(f, "%d %d\n", N, M);
        set<int> ys;
        for (int i = 1; i <= M; i ++) {
            int y1, y2, y3, y4, y;
            do {
                y1 = Rand() % N + 1;
                y2 = Rand() % N + 1;
                y3 = Rand() % N + 1;
                y4 = Rand() % N + 1;
                y = y1 << 24 | y2 << 16 | y3 << 8 | y4;
            } while (ys.count(y));
            fprintf(f, "%d %d %d %d\n", y1, y2, y3, y4);
            ys.insert(y);
        }
        fclose(f);
    }
    return 0;
}