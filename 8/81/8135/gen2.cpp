#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 3e5;

int N, M, A, D;
int a[MAX_N], b[MAX_N], c[MAX_N];
int f[MAX_N];

void gen1() {
    D = __gcd(N, M);
    for (int d = 0; d < D; d ++) {
        for (int j = 0; j <= A; j ++) {
            f[j] = 0;
        }
        f[0] = 1;
        for (int i = d; i < M; i += D) {
            while (1) {
                if (rand() % 3) {
                    b[i] = (rand() << 15 | rand()) % ((int)sqrt(A) + 1);
                } else {
                    b[i] = (rand() << 15 | rand()) % (A + 1);
                }
                if (1 <= b[i] && b[i] <= 10 && rand() % 2) continue;
                break;
            }
            for (int j = b[i]; j <= A; j ++) {
                f[j] |= f[j - b[i]];
            }
        }
        for (int i = d; i < N; i += D) {
            while (1) {
                a[i] = (rand() << 15 | rand()) % (A + 1);
                if (f[a[i]]) break;
            }
        }
    }
    for (int i = 0; i < N; i ++) {
        int t = (rand() << 15 | rand()) % (A + 1 - a[i]);
        c[i] = a[i] + t, a[i] = t;
    }
    FILE *f = fopen("datax.in", "w");
    fprintf(f, "%d %d\n", N, M);
    for (int i = 0; i < N; i ++) {
        fprintf(f, "%d%c", a[i], i + 1 < N ? ' ' : '\n');
    }
    for (int i = 0; i < M; i ++) {
        fprintf(f, "%d%c", b[i], i + 1 < M ? ' ' : '\n');
    }
    for (int i = 0; i < N; i ++) {
        fprintf(f, "%d%c", c[i], i + 1 < N ? ' ' : '\n');
    }
    fclose(f);
}

int main() {
    srand(12345);
    for (int i = 1; i < 1e9; i += rand());

    N = 200;
    M = 75;
    A = 200;
    gen1();
    




}