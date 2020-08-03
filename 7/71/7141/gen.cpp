#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

long long dis[MAX_N];

int main() {
    {
        int x = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
    }
    freopen("datax.in", "w", stdout);
    int N = 10;
    int M = 15;
    int X = 5;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % X + 1;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    set<pair<int,int>> e;
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        if (i < N) {
            x = (rand() << 15 | rand()) % i + 1;
            y = i + 1;
            z = (rand() << 15 | rand()) % min(X, 1000) + 1;
        } else {
            do {
                x = (rand() << 15 | rand()) % N + 1;
                y = (rand() << 15 | rand()) % N + 1;
                z = abs(dis[x] - dis[y]);
            } while (x == y || e.count(make_pair(x, y)) || z == 0);
        }
        printf("%d %d %d\n", x, y, z);
        dis[y] = dis[x] + z;
        e.insert(make_pair(x, y));
        e.insert(make_pair(y, x));
    }
    return 0;
}