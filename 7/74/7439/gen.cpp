#include <bits/stdc++.h>

using namespace std;

int fath[100000 + 5];
set<int> e[100000 + 5];
struct Edge {
    int u, v, w;
} edge[300000 + 5];

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    int N = 100000;
    int M = N * 3;
    int X = 1000;
    for (int i = 1; i <= M; i ++) {
        int u, v, w;
        do {
            if (i <= N - 1) {
                u = i + 1;
                v = i <= N * 0.50 ? i :
                    i <= N * 0.75 ? i - 1 - rand() % 10 :
                                    (rand() << 15 | rand()) % i + 1;
                w = (rand() << 15 | rand()) % (X - 1) + 2;
            } else {
                u = (rand() << 15 | rand()) % (N / 4) + (N * 0.75) + 1;
                v = (rand() << 15 | rand()) % (N / 4) + (N * 0.75) + 1;
                w = (rand() << 15 | rand()) % (X - 1 - 100) + 2 + 100;
            }
        } while (u == v || e[u].count(v));
        int j = (rand() << 15 | rand()) % i + 1;
        edge[i] = edge[j];
        edge[j] = (Edge) {u, v, w};
        e[u].insert(v);
        e[v].insert(u);
    }
    printf("%d %d\n", N, M);
    for (int i = M; i >= 1; i --) {
        int j = (rand() << 15 | rand()) % i + 1;
        swap(edge[i], edge[j]);
        if (rand() & 2) {
            swap(edge[i].u, edge[i].v);
        }
        printf("%d %d %d\n", edge[i].u, edge[i].v, edge[i].w);
    }
    return 0;
}