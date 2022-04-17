#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x9271);

int main() {
    for (int pid = 1; pid <= 10; pid ++) {
        int n = pid == 1 ? 100 : 1000;
        const int m_[] = {1, 2, 2, 3, 5, 6, 6, 6, 6, 6};
        int m = m_[pid - 1];
        int k = pid == 1 ? 12 : 100;

        for (int i = 7; i <= pid; i ++) k /= 2;
        int q = pid <= 6 ? 100 : 10000;
        char fn[100];
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d %d %d\n", n, m, k);
        for (int i = 1; i <= k; i ++) {
            int x, y;
            x = Rand() % n + 1;
            y = Rand() % m + 1;
            fprintf(f, "%d %d\n", x, y);
        }
        fprintf(f, "%d\n", q);
        for (int i = 1; i <= q; i ++) {
            int x, y;
            x = Rand() % (n - 1) + 1;
            y = Rand() % m + 1;
            fprintf(f, "%d %d\n", x, y);
        }
        fclose(f);
    }
    return 0;
}