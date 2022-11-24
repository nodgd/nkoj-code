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

    int N = 100000;
    int Q = 200000;
    printf("%d %d\n", N, Q);
    for (int i = 1; i <= Q; i ++) {
        int op = Rand() % 2 + 1, l, r, u, v;
        if (op == 1) {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
            printf("1 %d %d\n", l, r);
        } else {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
            u = Rand() % (N - r + l) + 1;
            v = l + r - u;
            printf("2 %d %d %d %d\n", l, r, u, v);
        }
    }
    return 0;
}