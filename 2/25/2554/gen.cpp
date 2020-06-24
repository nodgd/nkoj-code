#include <bits/stdc++.h>

using namespace std;

char a[1 << 20];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    const int N_[] = {0,
        100,
        1000, 1000,
        10000, 10000,
        100000, 100000,
        1000000, 1000000, 1000000,
    };
    for (int T = 1; T <= 10; T ++) {
        char fn[100];
        sprintf(fn, "data/data%d.in", T);
        int N = N_[T];
        for (int i = 1, m = -1; i <= N; i ++) {
            if (i == 1 << m + 1) a[i] = 'a' + ++ m;
            else a[i] = a[i - (1 << m)];
            if (i > N * 0.25) a[i] = "dnodg"[i % 5];
            if (i > N * 0.50) a[i] = 'a' + rand() % 26;
            if (i > N * 0.75) a[i] = rand() % 2 ? 'a' + rand() % 2 : 'z' - rand() % 2;
        }
        FILE *f = fopen(fn, "w");
        fprintf(f, "%s\n", a + 1);
        fclose(f);
    }
    return 0;
}