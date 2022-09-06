#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand;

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
        Rand.seed(x);
    }

    int N, X, Y;
    N = 10;
    X = Y = 10;

    printf("%d\n", N);
    set<pair<int,int>> s;
    for (int i = 1; i <= N; i ++) {
        int x, y;
        do {
            x = Rand() % X + 1;
            y = Rand() % Y + 1;
        } while (s.count(make_pair(x, y)));
        printf("%d %d\n", x, y);
        s.insert(make_pair(x, y));
    }
    return 0;
}