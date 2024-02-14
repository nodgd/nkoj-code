#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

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
    int N = 60;
    int M = 500;
    int Q = 1e5;
    printf("%d %d %d\n", N, M, Q);
    set<pair<int,int>> es;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        do {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
        } while (x == y || es.count(make_pair(x, y)));
        es.insert(make_pair(x, y));
        es.insert(make_pair(y, x));
        printf("%d %d\n", x, y);
    }
    for (int i = 1; i <= Q; i ++) {
        int x, y, k;
        do {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
        } while (x == y);
        k = Rand() % N + 1;
        printf("%d %d %d\n", x, y, k);
    }
    return 0;
}