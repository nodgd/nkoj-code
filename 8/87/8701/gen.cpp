#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;

int N, a[MAX_N][MAX_N];

void random_latin_matrix() {
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            a[i][j] = (i + j - 2) % N + 1;
        }
    }
    for (int k = 1; k <= N * 100; k ++) {
        if (rand() % 2) {
            int i1 = (rand() << 15 | rand()) % N + 1;
            int i2 = (rand() << 15 | rand()) % N + 1;
            for (int j = 1; j <= N; j ++) {
                swap(a[i1][j], a[i2][j]);
            }
        } else {
            int j1 = (rand() << 15 | rand()) % N + 1;
            int j2 = (rand() << 15 | rand()) % N + 1;
            for (int i = 1; i <= N; i ++) {
                swap(a[i][j1], a[i][j2]);
            }
        }
    }
}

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
    N = 10;

    FILE *f = fopen("datax.in", "w");
    fprintf(f, "%d\n", N);
    random_latin_matrix();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            // a[i][j] = (i + j - 2) % N + 1;
            fprintf(f, "%d%c", a[i][j], j < N ? ' ' : '\n');
        }
    }
    fprintf(f, "\n");
    random_latin_matrix();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            // a[i][j] = N + 1 - a[i][j];
            fprintf(f, "%d%c", a[i][j], j < N ? ' ' : '\n');
        }
    }
    return 0;
}