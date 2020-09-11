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
        fprintf(f, "%d\n",x + 1);
        fclose(f);
        srand(x);
    }
    freopen("datax.in", "w", stdout);
    int N = 6;
    int M = 6;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 2 + 1;
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        swap(l, l < r ? l : r);
        printf("%d %d %d\n", op, l, r);
    }
    return 0;
}