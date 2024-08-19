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

    int N = 100000;
    int M = 100000;
    int Q = 100000;
    int S = 1e5;
    printf("%d %d\n", N, M);
    set<pair<int,int>> sp;
    set<int> ss;
    for (int i = 1; i <= M; i ++) {
        int r, c, s;
        do {
            r = Rand() % N + 1;
            c = Rand() % N + 1;
        } while (sp.count(make_pair(r, c)));
        sp.insert(make_pair(r, c));
        s = Rand() % S + 1;
        ss.insert(s);
        printf("%d %d %d\n", r, c, s);
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int x, y, t, k;
        t = Rand() % N + 1;
        x = Rand() % (N - t + 1) + 1;
        y = Rand() % (N - t + 1) + 1;
        long long u = t * (t + 1ll) >> 1;
        long long v = 1ll * N * N;
        int m = ceil((M * u * 1.3) / v);
        k = Rand() % m + 1;
        printf("%d %d %d %d\n", x, y, t, k);
    }
    return 0;
}