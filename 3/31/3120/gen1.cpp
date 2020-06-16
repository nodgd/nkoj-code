#include <bits/stdc++.h>

using namespace std;

int E;
struct Edge { int x, y; } e[400000 + 5];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data1.in", "w", stdout);
    int N = 400000;
    e[++ E] = (Edge) {1, N / 2 + 1};
    for (int i = 2; i <= N / 2; i ++) {
        int j = i >> 1;
        if (i > N * 0.2) j = i - 1;
        if (i > N * 0.3) j = rand() % 4 + 1;
        if (i > N * 0.4) j = (rand() << 15 | rand()) % (i - 1) + 1;

        j = max(1, min(i - 1, j));
        e[++ E] = (Edge) {i, j};
        e[++ E] = (Edge) {i + N / 2, j + N / 2};
    }
    for (int i = 1; i <= E; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        if (rand() % 2) {
            swap(e[i].y, e[i].x);
        }
        swap(e[i], e[j]);
    }
    printf("%d\n", N);
    for (int i = 1; i <= E; i ++) {
        printf("%d %d\n", e[i].x, e[i].y);
    }
    return 0;
}