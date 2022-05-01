#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

int p[200000];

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

    int X = 5;
    int Y = 5;
    int N = Rand() % (X * Y) + 1;
    freopen("datax.in", "w", stdout);
    printf("%d\n", N);
    set<int> s;
    for (int i = 1; i <= N; i ++) {
        int x, y;
        do {
            x = Rand() % X + 1;
            y = Rand() % Y + 1;
        } while (s.count(x << 4 | y));
        s.insert(x << 4 | y);
        p[i] = x << 4 | y;
    }
    sort(p + 1, p + 1 + N);
    for (int i = 1; i <= N; i ++) {
        int x = p[i] >> 4, y = p[i] & 15;
        printf("%d %d\n", x, y);
    }
    return 0;
}