#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;

int N, s[MAX_N], K, r[MAX_N];
int fath[MAX_N];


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
    }
    for (int i = 0; i < 1e9; i += rand());
    freopen("data/data20.in", "w", stdout);
    N = 300000;

    for (int i = 1; i <= N; i ++) s[i] = i;
    int n = N;
    
    for (int i = 1; n > 2000; ) {
        int m = 100 - rand() % 30;

        int u = s[n --];
        for (int j = 1; j <= m; j ++) {
            int v = s[n --];
            fath[u] = fath[v] = s[n];
            u = s[n --];
        }
        r[++ K] = u;
    }
    fprintf(stderr, "n=%d, K=%d\n", n, K);
    for (; K; n --) {
        assert(n);
        if (K) fath[r[K --]] = s[n];
        if (K) fath[r[K --]] = s[n];
        if (K) fath[r[K --]] = s[n];
        fath[s[n]] = s[n - 1];
    }
    assert(K == 0);
    for (int i = n; i > 1; i --) {
        fath[s[i]] = s[i - 1];
    }


    for (int i = 2; i <= N; i ++) {
        assert(1 <= fath[i] && fath[i] < i);
    }
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        printf("%d%c", fath[i], i < N ? ' ' : '\n');
    }
    return 0;
}