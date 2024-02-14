#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
const int MAX_N = 100000 + 5;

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

    int N = 10;
    int S = 10;
    int M = 10000;

    printf("%d %d %d\n", N, S, M);
    static int p[MAX_N], fa[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 2, p + 1 + N, Rand);
    for (int i = 2; i <= N; i ++) {
        int j = Rand() % (i - 1) + 1;
        fa[p[i]] = p[j];
    }
    for (int i = 2; i <= N; i ++) {
        printf("%d%c", fa[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        p[i] = Rand() % N + 1;
        printf("%d%c", p[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int l, r, x;
        l = Rand() % N + 1;
        r = Rand() % N + 1;
        if (l > r) swap(l, r);
        x = Rand() % N + 1;
        printf("%d %d %d\n", l, r, x);
    }
    return 0;
}