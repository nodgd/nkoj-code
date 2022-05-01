#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

const int MAX_N = 200000 + 5;
int h[MAX_N];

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
    
    int N = 8;
    int Q = 100;
    freopen("datax.in", "w", stdout);
    printf("%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) h[i] = i;
    shuffle(h + 1, h + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", h[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int a, b, c, d;
        do {
            a = Rand() % N;
            b = Rand() % N;
            c = Rand() % N;
            d = Rand() % N;
        } while (a > b || b >= c || c > d);
        printf("%d %d %d %d\n", a, b, c, d);
    }
    return 0;
}