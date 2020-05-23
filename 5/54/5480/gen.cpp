#include <bits/stdc++.h>

using namespace std;

int vis[2000005];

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
        for (int i = 0; i < 1e9; i += rand());
    }
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int M = 500;
    int N = 0, n = 0;
    int X = 500;
    printf("%d\n", M);
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 3 + 1;
        op -= op == 2 && n == 0;
        if (op == 1 || op == 3) {
            int x = (rand() << 15 | rand()) % X + 1;
            int y = (rand() << 15 | rand()) % X + 1;
            N += op == 1;
            n += op == 1;
            printf("%d %d %d\n", op, x, y);
        } else {
            int k;
            do {
                k = (rand() << 15 | rand()) % N + 1;
            } while (vis[k]);
            vis[k] = 1;
            n --;
            printf("%d %d\n", op, k);
        }
    }
    return 0;
}