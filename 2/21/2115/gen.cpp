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
    freopen("datax.in", "w", stdout);
    int N = 3;
    int Q = 7;
    int V = 5;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % (V + V + 1) - V;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int op = rand() % 7;
        int x = (rand() << 15 | rand()) % N + 1;
        int y = (rand() << 15 | rand()) % N + 1;
        int v = (rand() << 15 | rand()) % (V + V + 1) - V;
        if (op == 0) {
            printf("U %d %d\n", x, y);
        } else if (op == 1) {
            printf("A1 %d %d\n", x, v);
        } else if (op == 2) {
            printf("A2 %d %d\n", x, v);
        } else if (op == 3) {
            printf("A3 %d\n", v);
        } else if (op == 4) {
            printf("F1 %d\n", x);
        } else if (op == 5) {
            printf("F2 %d\n", x);
        } else if (op == 6) {
            printf("F3\n");
        }
    }
    return 0;
}