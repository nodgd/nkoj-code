#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 5000000 + 5;

i64 x[MAX_N], r[MAX_N], v[MAX_N];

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
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 6;
    i64 M = 10;
    int V = 20;
    for (int i = 1; i <= N; i ++) {
        x[i] = ((i64)rand() << 30 | rand() << 15 | rand()) % (M + 1);
        int j = (rand() << 15 | rand()) % i + 1;
        r[i] = r[j], r[j] = i;
        v[i] = rand() % V + 1;
    }
    sort(x + 1, x + 1 + N);
    printf("%d %lld\n", N, M);
    for (int i = 1; i <= N; i ++) {
        printf("%lld %lld %lld\n", x[i], r[i], v[i]);
    }
    return 0;
}