#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;
int fath[MAX_N];
int ver[MAX_N];

int main() {
    mt19937_64 Rand;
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

    int N = 7;
    long long K = Rand() % 1000000000000000000ll;
    K = Rand() % (1 << (N + 1) / 2);
    printf("%d\n", N);
    printf("%lld\n", K);
    for (int i = 2; i <= N; i ++) {
        printf("%d%c", i - 1, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        fath[i] = Rand() % (i - 1) + 1;
        printf("%d%c", fath[i] - 1, i < N ? ' ' : '\n');
    }
    int cnt = 0;
    for (int i = 1; i <= N; i ++) {
        if (!fath[i] || !ver[fath[i]]) {
            ver[i] = Rand() & 1;
        }
        cnt += ver[i];
    }
    printf("%d\n", cnt);
    for (int i = 1, t = 0; i <= N; i ++) {
        if (ver[i]) {
            if (t ++) printf(" ");
            printf("%d", i - 1);
        }
    }
    printf("\n");
    return 0;
}