#include <bits/stdc++.h>

using namespace std;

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
    }
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data1.in", "w", stdout);
    int Q = 300000;
    int N = Q / 2 + 5;
    int V = 1000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        // int a = (rand() << 15 | rand()) % (V + V + 1) - V;
        int a = 0;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        if (i <= Q / 2) {
            int x = rand() % 2 ? 1 : i;
            int y = i + 1;
            printf("U %d %d\n", y, x);
        } else {
            int x = (rand() << 15 | rand()) % N + 1;
            printf("F1 %d\n", x);
        }
    }
    return 0;
}