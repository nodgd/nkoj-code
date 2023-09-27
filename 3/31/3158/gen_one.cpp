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
    int Q = 5;
    int A = 5;
    printf("%d %d\n", N, Q);
    static int a[MAX_N];
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % A + 1;
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        char op = Rand() & 1 ? 'A' : 'C';
        int x, y;
        if (op == 'A') {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
            if (x > y) swap(x, y);
        } else {
            x = Rand() % N + 1;
            y = Rand() % A + 1;
        }
        printf("%c %d %d\n", op, x, y);
    }
    return 0;
}