#include <bits/stdc++.h>

using namespace std;

int a[200000 + 5];

int main() {
    {
        int t = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &t);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", t + 1);
        fclose(f);
        srand(t);
    }
    freopen("data/data10.in", "w", stdout);
    int N = 200000 - rand() % 100;
    int M = 200000 - rand() % 100;
    int A = 200000 - rand() % 100;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        // a[i] = (rand() << 15 | rand()) % A + 1;
        a[i] = A;
    }
    for (int i = 1, sc = 0; i < A; i ++) {
        int c = log2(N) - log2(i) + 0.5;
        c = min(c, N - sc - 5);
        sc += c;
        for (int k = 1; k <= c; k ++) {
            while (true) {
                int j = (rand() << 15 | rand()) % N + 1;
                if (a[j] > i) {
                    a[j] = i;
                    break;
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }

    for (int i = 1; i <= M; i ++) {
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        if (l > r) swap(l, r);
        printf("%d %d\n", l, r);
    }
    return 0;
}