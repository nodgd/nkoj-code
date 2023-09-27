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
    int T = 1;
    printf("%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = 1;
        int Q = 8;
        int D = 10;
        int c1 = Rand() % Q + 1;
        printf("%d %d\n", Q, c1);
        for (int i = 1; i <= Q; i ++) {
            int op = Rand() % 2;
            int x = Rand() % N + 1;
            int c = Rand() % Q + 1;
            int d = Rand() % D + 1;
            if (op == 0) {
                printf("%d %d %d %d\n", op, x, c, d);
                N ++;
            } else {
                printf("%d %d %d\n", op, x, c);
            }
        }
    }
    return 0;
}