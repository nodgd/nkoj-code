#include <bits/stdc++.h>

using namespace std;

int a[305], b[305];

int main() {
    {
        int x = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
        for (int i = 1; i < 1e9; i += rand());
    }
    freopen("datax.in", "w", stdout);
    int N = 10;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int j = rand() % i + 1;
        a[i] = a[j];
        a[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        int k = 1;
        while (k < N && rand() % 3 == 0) {
            k ++;
        }
        printf("%d ", k);
        printf("%d%c", a[i], k == 1 ? '\n' : ' ');
        b[a[i]] = i;
        for (k --; k --;) {
            int j = rand() % N + 1;
            while (b[j] == i) {
                j = rand() % N + 1;
            }
            printf("%d%c", j, k ? ' ' : '\n');
            b[j] = i;
        }
    }
    for (int i = 1; i <= N; i ++) {
        int x = 1e6;
        if (rand() % 2) x = -x;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    return 0;
}