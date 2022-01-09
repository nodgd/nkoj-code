#include <bits/stdc++.h>

using namespace std;

struct Edge {
    int x, y, z;
    bool operator < (const Edge &e) const {
        return x < e.x || x == e.x && y < e.y;
    }
};

int main() {
    mt19937 Rand;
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

    int N = 4;
    int M = 4;
    int K = 100;
    printf("%d %d %d %d %d\n", N, M, 1, N, K);
    set<Edge> es;
    for (int i = 1; i <= M; i ++) {
        Edge e;
        e.z = Rand() % 8 + 1;
        do {
            e.x = Rand() % N + 1;
            e.y = Rand() % N + 1;
        } while (e.x == e.y || es.count(e));
        es.insert(e);
    }
    for (auto e: es) {
        printf("%d %d %d\n", e.x, e.y, e.z);
    }
    return 0;
}