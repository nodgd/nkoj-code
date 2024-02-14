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
        Rand.seed(x);
    }

    int N = 700;
    int X = 20;
    int R = 100;
    printf("%d\n", N);
    set<pair<int,int>> s;
    for (int i = 1; i <= N; i ++) {
        int x, y, r;
        do {
            x = Rand() % (X << 1 | 1) - X;
            y = Rand() % (X << 1 | 1) - X;
        } while (s.count(make_pair(x, y)));
        s.insert(make_pair(x, y));
        r = Rand() % X + 1;
        r = R;
        printf("%d %d %d\n", x, y, r);
    }
    return 0;
}