#include <bits/stdc++.h>

using namespace std;

int main() {
    if (1) {
        int x = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        srand(x);
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
    }
    freopen("datax.in", "w", stdout);
    int N = 10;
    int M = 4;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = rand() & 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 5;
        int l = rand() % N;
        int r = rand() % N;
        if (l > r) {
            swap(l, r);
        }
        printf("%d %d %d\n", op, l, r);
    }
    return 0;
}