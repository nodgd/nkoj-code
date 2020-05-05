#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int a[MAX_N], b[MAX_N], c[MAX_N];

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
    int N = 30;
    int M = N;
    set<int> A, B, C;
    for (int i = 1; i <= N; i ++) {
        int x, y, z;
        do {
            x = rand() % M + 1;
            y = rand() % M + 1;
            z = y + y - x;
        } while (z < 1 || z > M || A.count(x) || B.count(y) || C.count(z));
        int j = rand() % i + 1;
        a[i] = a[j];
        a[j] = x;
        j = rand() % i + 1;
        b[i] = b[j];
        b[j] = y;
        j = rand() % i + 1;
        c[i] = c[j];
        c[j] = z;
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", b[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", c[i], i < N ? ' ' : '\n');
    }
    return 0;
}