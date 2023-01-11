#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
mt19937 Rand;
int N, M, A;
int a[MAX_N], f[21][MAX_N], g[21][MAX_N];

int main() {
    if (1) {
        int x = 1;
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
    N = 5;
    M = 5;
    A = 1;
    printf("%d %d\n", N, M);
    int AA = (1 << A) - 1;
    a[0] = Rand() & AA;
    for (int i = 1; i <= N; i ++) {
        // a[i] = a[i - 1];
        // if (Rand() % 5 == 0) {
        //     int j = Rand() % A;
        //     a[i] ^= 1 << j;
        // }
        a[i] = Rand() & AA;
        f[0][i] = g[0][i] = a[i];
    }
    for (int j = 1; 1 << j <= N; j ++) {
        for (int i = N - (1 << j) + 1, k = 1 << j - 1; i >= 1; i --) {
            f[j][i] = f[j - 1][i] | f[j - 1][i + k];
            g[j][i] = g[j - 1][i] & g[j - 1][i + k];
        }
    }
    for (int i = 1; i <= M; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
        } while (l > r || r > N || l == r);
        int op = Rand() % 2 + 1, j, x;
        for (j = 0; 1 << j + 1 <= r - l + 1; j ++);
        if (op == 1) {
            x = f[j][l] | f[j][r - (1 << j) + 1];
        } else {
            x = g[j][l] & g[j][r - (1 << j) + 1];
        }
        printf("%d %d %d %d\n", op, l, r, x);
    }
    return 0;
}