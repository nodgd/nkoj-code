#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 55;
int fath[MAX_N], a[MAX_N];
char m[MAX_N][MAX_N];

int main() {
    {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d", x + 1);
        fclose(f);
        srand(x);
    }
    freopen("datax.in", "w", stdout);
    int N = 5;
    printf("%d\n", N);
    a[1] = N + 1;
    for (int i = 1; i <= N; i ++) {
        int k, f;
        while (true) {
            k = rand() % N + 1;
            bool ok = true;
            for (int j = 1; j <= i; j ++) {
                if (k == a[j]) {
                    ok = false;
                }
            }
            if (ok) {
                break;
            }
        }
        f = a[rand() % i + 1];
        fath[k] = f;
        a[i + 1] = k;
        // printf("i=%d, k=%d, f=%d\n", i, k, f);
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N + 1; j ++) {
            m[i][j] = 'N';
        }
    }
    for (int i = 1; i <= N; i ++) {
        // printf("fath[%d]=%d\n", i, fath[i]);
        m[i][fath[i]] = 'Y';
    }
    for (int i = 1; i <= N * 2; i ++) {
        int j = rand() % N + 2;
        int k = rand() % N + 2;
        if (j > k) {
            swap(j, k);
        }
        if (j < k) {
            m[a[k]][a[j]] = 'Y';
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%c", m[i][N + 1]);
    }
    printf("\n");
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            printf("%c", m[i][j]);
        }
        printf("\n");
    }
    return 0;
}