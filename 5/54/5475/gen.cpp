#include <bits/stdc++.h>

using namespace std;

int a[40000 + 5];

int main() {
    {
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
    }
    int T = 15;
    int N = 20000;
    int K = 10;

    char fn[100];
    sprintf(fn, "data/data%d.in", T);
    freopen(fn, "w", stdout);
    int ty = T % 4;
    printf("%d %d\n", N, K);
    for (int i = 1; i <= N; i ++) a[i] = i;
    if (ty == 1 || 1) {
        random_shuffle(a + 1, a + 1 + N);
    } else if (ty == 2) {
        for (int i = 1; i <= 5; i ++) {
            int l = (rand() << 15 | rand()) % (N - N / 5) + 1;
            int r = l + N / 5 - 1;
            random_shuffle(a + l, a + r + 1);
        }
    } else if (ty == 3 || ty == 0) {
        for (int i = 1; i <= N; i ++) {
            int j = (rand() << 15 | rand()) % N + 1, k;
            do {
                k = j + 5 - (rand() << 15 | rand()) % 11;
            } while (k < 1 || k > N);
            swap(a[j], a[k]);
        }
        if (ty == 0) {
            for (int i = 1; i < N - i + 1; i ++) {
                swap(a[i], a[N - i + 1]);
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}