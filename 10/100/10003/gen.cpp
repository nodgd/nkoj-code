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
    int N = 200000;
    int M = 30;
    int Q = 1000000;
    int A = 1000000000;
    int Z = 26;
    printf("%d %d %d\n", N, M, Q);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % A + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        char c = 'a' + Rand() % Z;
        printf("%c", c);
    }
    printf("\n");
    for (int i = 1; i <= M; i ++) {
        char c = 'a' + Rand() % Z;
        printf("%c", c);
    }
    printf("\n");
    for (int i = 1; i <= Q; i ++) {
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (l > r) swap(l, r);
        printf("%d %d\n", l, r);
    }
    return 0;
}