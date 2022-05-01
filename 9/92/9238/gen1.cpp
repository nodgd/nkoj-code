#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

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
        Rand.seed(x);
    }
    
    int N = 300;
    int M = 20;
    M = min((long long) M, 1ll * N * (N + 1) >> 1);
    int Q = 300;
    int A = 1000;

    freopen("datax.in", "w", stdout);
    printf("%d %d %d\n", N, M, Q);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % (A + 1);
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    set<pair<int,int>> s;
    for (int i = 1; i <= Q; i ++) {
        int l, r;
        do {
            l = Rand() % N + 1;
            r = Rand() % N + 1;
            if (l > r) swap(l, r);
        } while (s.count(make_pair(l, r)));
        s.insert(make_pair(l, r));
        printf("%d %d\n", l, r);
    }
    return 0;
}