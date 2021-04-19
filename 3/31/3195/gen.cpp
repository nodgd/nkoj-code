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
        for (int i = 1; i < 1e9; i += rand());
    }
    freopen("datax.in", "w", stdout);
    int N = 5000;
    int M = 5000;
    int V = 700;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % (V + 1);
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    printf("%d\n", M);
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 3 + 1;
        if (N == 70000 && op == 3) op = 1; 
        if (op == 1) {
            int l = (rand() << 15 | rand()) % N + 1;
            int r = (rand() << 15 | rand()) % N + 1;
            if (l > r) swap(l, r);
            int k = (rand() << 15 | rand()) % (r - l + 1) + 1;
            printf("Q %d %d %d\n", l, r, k);
        } else if (op == 2) {
            int p = (rand() << 15 | rand()) % N + 1;
            int v = (rand() << 15 | rand()) % (V + 1);
            printf("M %d %d\n", p, v);
        } else {
            int p = (rand() << 15 | rand()) % ++ N + 1;
            int v = (rand() << 15 | rand()) % (V + 1);
            printf("I %d %d\n", p, v);
        }
    }
    return 0;
}