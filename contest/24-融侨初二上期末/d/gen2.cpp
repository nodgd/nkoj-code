#include <bits/stdc++.h>

using namespace std;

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
    }
    freopen("data/data10.in", "w", stdout);
    int N = 500000;
    int V = 2000;
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.33) j = max(1, i - 1 - rand() % 10);
        if (i > N * 0.67) j = (rand() << 15 | rand()) % (i - 1) + 1;
        int d = (rand() << 15 | rand()) % V + 1;
        printf("%d %d %d\n", j, i, d);
    }
    return 0;
}