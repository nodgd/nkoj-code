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
        srand(x);
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
    }
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int Tt = 5;
    printf("%d\n", Tt);
    while (Tt --) {
        int N = 10;
        printf("%d\n", N);
        for (int i = 1; i <= N; i ++) {
            int a = rand() % N + 1;
            printf("%d%c", a, i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= N; i ++) {
            int b = rand() % N + 1;
            printf("%d%c", b, i < N ? ' ' : '\n');
        }
        set<int> C;
        for (int i = 1; i <= N; i ++) {
            int c;
            while (true) {
                c = rand() % N + 1;
                if (C.count(c) == 0) {
                    break;
                }
            }
            printf("%d%c", c, i < N ? ' ' : '\n');
        }
        printf("\n");
    }
    return 0;
}