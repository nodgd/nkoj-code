#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int a[MAX_N];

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
        for (int i = 1; i < 1e9; i += rand());
    }
    freopen("data/data5.in", "w", stdout);
    int N = 100000;
    int M = 300000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j];
        a[j] = i;
    }
    set<pair<int,int>> e;
    int x = 0, y = 1, d = 1;
    for (int i = 1; i <= M; i ++) {
        if (d <= 2500) {
            x ++, y ++;
            if (y > N) {
                d *= 50;
                x = 1;
                y = x + d;
            }
        }
        if (d > 2500) {
            do {
                x = (rand() << 15 | rand()) % N + 1;
                y = (rand() << 15 | rand()) % N + 1;
                swap(x, x > y ? y : x);
            } while (x == y || e.count(make_pair(x, y)));
        }
        e.insert(make_pair(x, y));
        printf("%d %d\n", a[x], a[y]);
    }
    return 0;
}