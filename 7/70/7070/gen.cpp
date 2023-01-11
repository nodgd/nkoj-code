#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        Rand.seed(x);
    }
    int N = 5;
    int Q = 3;
    int A = 6;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % A + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % A + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int j = Rand() % N + 1;
        int a = Rand() % A + 1;
        printf("%d %d\n", j, a);
    }
    return 0;
}