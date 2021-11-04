#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;

int fath[MAX_N];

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
        srand(x);
        for (int i = 1; i < 1e9; i += rand());
    }

    int N = 250000;
    int M = 5000;
    int P = 1e9;
	P -= (rand() << 15 | rand()) % (P / 3) & ~1;
    // P = rand() % 4 + 1;
    int D = 1000;
    freopen("datax.in", "w", stdout);
    printf("%d %d %d\n", N, M, P);
    for (int i = 2; i <= N; i ++) {
        fath[i] = (rand() << 15 | rand()) % (i - 1) + 1;
        if (i % D == 0) fath[i] = 1;
        else if (i % D == 1) fath[i] = i - 1;
        else fath[i] = i / D * D + 1;
        printf("%d%c", fath[i], i < N ? ' ' : '\n');
    }
    int x, y;
    for (int i = 1; i <= M; i ++) {
        if (i == 1 || rand() % 10) {
            x = (rand() << 15 | rand()) % (N - 1) + 2;
            y = fath[x];
            if (rand() % 2) swap(x, y);
        }
        printf("%d %d\n", x, y);
    }
    return 0;
}