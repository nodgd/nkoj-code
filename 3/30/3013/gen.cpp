#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;

int N, a[MAX_N], p[MAX_N];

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
    freopen("datax.in", "w", stdout);
    for (int i = 1; i < 1e9; i += rand());
    N = 20;
    for (int i = 1; i <= N >> 1; i ++) {
        int j = rand() % i + 1;
        p[i] = p[j];
        p[j] = i;
    }
    for (int i = 1, n = N >> 1; n; i ++) {
        int k = rand() % 2 + 1;
        k = min(n, k);
        while (k --) {
            a[p[n --]] = i;
        }
    }
    for (int i = 1, j = 1, k = 1; k <= N; ) {
        if (i <= N >> 1 && (j > N >> 1 || rand() % 2)) {
            p[k ++] = a[i ++];
        } else {
            p[k ++] = a[j ++];
        }
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", p[i], i < N ? ' ' : '\n');
    }
    return 0;
}