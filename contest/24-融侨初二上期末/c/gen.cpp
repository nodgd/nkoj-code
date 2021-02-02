#include <bits/stdc++.h>

using namespace std;

int a[100000 + 5], st[100000 + 5];
struct Edge {
    int x, y, z;
} e[300000 + 5];

int main() {
    srand(time(0));
    freopen("data/data6.in", "w", stdout);
    int N = 100000;
    int M = 300000;
    int D = 1000000;
    for (int i = 1; i <= N; i ++) {
        a[i] = i;
    }
    random_shuffle(a + 1, a + 1 + N);
    for (int i = 1; i <= M; i ++) {
        if (i < N && (rand() % 100)) {
            int d = (rand() << 15 | rand()) % (D / 5) + 1;
            e[i] = (Edge) {a[i], a[i < N ? i + 1 : 1], d};
        } else {
            int x = (rand() << 15 | rand()) % N + 1;
            int y = (rand() << 15 | rand()) % N + 1;
            int d = (rand() << 15 | rand()) % (D / 1) + 1;
            e[i] = (Edge) {a[x], a[y], d};
        }
    }
    random_shuffle(e + 1, e + 1 + M);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % N + 1;
        x = i;
        st[a[x]] = 1;
    }
    printf("%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        printf("%d %d %d\n", e[i].x, e[i].y, e[i].z);
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", st[i], i < N ? ' ' : '\n');
    }
    return 0;
}