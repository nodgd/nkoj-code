#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;

int a[MAX_N];

int main() {
    {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
        for (int i = 1; i <= 1e9; i += rand());
    }
    freopen("data/data10.in", "w", stdout);
    int N = 300000;
    int A = 1000000000;
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j;
        if (i <= N / 3) j = i >> 1;
        else if (i <= N * 2 / 3) j = i - 1 - rand() % 3;
        else j = (rand() << 15 | rand()) % (i - 1) + 1;
        printf("%d%c", j, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = (A / 2 / N * (i)) + (rand() << 15 | rand()) % (A / 100 - 5) + 1;
        a[i] = max(min(a[i], A), 1);
        int j = i - 1 - rand() % (int) ceil(sqrt(N));
        if (j > 1 && rand() % 4 == 0) {
            swap(a[i], a[j]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}