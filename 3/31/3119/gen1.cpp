#include <bits/stdc++.h>

using namespace std;

int E, w[200000 + 5];
struct Edge { int x, y, z; } e[200000 + 5];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data4.in", "w", stdout);
    int N = 10;
    int W = 100000000;
    int Z = 1000;
    for (int i = 1; i <= N / 2; i ++) {
        w[i] = (rand() << 15 | rand()) % (W + 1);
        w[i + N / 2] = w[i];
    }
    e[++ E] = (Edge) {1, N / 2 + 1, rand() % Z + 1};
    for (int i = 2; i <= N / 2; i ++) {
        int j = i >> 1;
        if (i > N * 0.2) j = i - 1;
        if (i > N * 0.3) j = rand() % 4 + 1;
        if (j > N * 0.4) j = (rand() << 15 | rand()) % (i - 1) + 1;
        int z = (rand() << 15 | rand()) % Z + 1;
        e[++ E] = (Edge) {i, j, z};
        e[++ E] = (Edge) {i + N / 2, j + N / 2, z};
    }
    for (int i = 1; i <= E; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        if (rand() % 2) {
            swap(e[i].y, e[i].x);
        }
        swap(e[i], e[j]);
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", w[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= E; i ++) {
        printf("%d %d %d\n", e[i].x, e[i].y, e[i].z);
    }
    return 0;
}