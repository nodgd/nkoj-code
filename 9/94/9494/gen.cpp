#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

const int MAX_N = 1000000 + 5;

int b[MAX_N], p[MAX_N], u[MAX_N];
int bt[MAX_N];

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
    int M = 10;
    for (int i = 1; i <= N; i ++) {
        b[i] = Rand() % (M + 1);
        if (i < N) {
            p[i] = Rand() % (M + 1);
            do {
                u[i] = Rand() % (p[i] + 1);
            } while (p[i] - u[i] > b[i] - bt[i] + b[i + 1]);
            bt[i + 1] = max(0, p[i] - u[i] - b[i] + bt[i]);
        }
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", b[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i < N; i ++) {
        printf("%d%c", p[i], i + 1< N ? ' ' : '\n');
    }
    for (int i = 1; i < N; i ++) {
        printf("%d%c", u[i], i + 1 < N ? ' ' : '\n');
    }
    return 0;
}