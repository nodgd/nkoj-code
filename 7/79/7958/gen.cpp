#include <bits/stdc++.h>

using namespace std;

int p[300000 + 5], d[300000 + 5];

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
    }
    freopen("data/data9.in", "w", stdout);
    int N = 5000;
    int n = N / 10;
    for (int i = 2; i <= N; i ++) {
        if (i <= n) {
            if (rand() % 5) p[i] = i - 10 - rand() % 3;
            else p[i] = i - 1 - rand() % 3;
            p[i] = min(max(p[i], 1), i - 1);
        } else if (i > n && i < n * 4) {
            p[i] = i - 1 - (i & 1);
            p[i] = min(max(p[i], 1), i - 1);
            // p[i] = (rand() << 15 | rand()) % (i - n) + n;
        } else if (i == n * 4 || i == n * 7) {
            p[i] = p[i - n * 3];
        } else if (i > n * 4) {
            p[i] = p[i - n * 3] + n * 3;
        }
        if (n * 4 - 20 <= i && i <= n * 4 - 1 || 
            n * 7 - 20 <= i && i <= n * 7 - 1 || 
            n * 10 - 20 <= i && i <= n * 10 - 1) {
            p[i] = i - 1 - rand() % 10;
        }
        p[i] = min(max(p[i], 1), i - 1);
        d[i] = d[p[i]] + 1;
    }
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        printf("%d%c", p[i], i < N ? ' ' : '\n');
    }
    return 0;
}