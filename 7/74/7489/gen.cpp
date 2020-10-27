#include <bits/stdc++.h>

using namespace std;

struct Edge {
    int u, v, t, w;
};

int a[500000 + 5];
Edge e[1000000 + 5];
set<int> es[500000 + 5];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand() & 0xffff);
    freopen("hot20.in", "w", stdout);
    int N = 500000;
    int M = 1000000;
    int T = 10000;
    int W = 100000000;
    for (int i = 1; i <= N; i ++) {
        int j = rand() % i + 1;
        a[i] = a[j], a[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        int j = rand() % i + 1;
        swap(a[i], a[j]);
    }
    for (int i = 1; i <= M; i ++) {
        int u, v, t, w;
        if (i < N) {
            u = i <= N * 0.25 ? i + 1 >> 1 :
                i <= N * 0.50 ? i :
                i <= N * 0.75 ? i - rand() % 10 :
                rand() % i + 1;
            v = i + 1;
            t = rand() % (T / 2 + 101);
            w = rand() % (W + 1);
        } else {
            do {
                u = rand() % N + 1;
                v = u + 1 + rand() % 5;
            } while (u == v || v > N);
            t = rand() % (T / 2 + 101) + T / 2 - 100;
            w = rand() % (W / 20 + 1);
        }
        u = a[u], v = a[v];
        if (rand() % 1001 % 2) {
            swap(u, v);
        }
        e[i] = (Edge) {u, v, t, w};
    }
    for (int i = 1; i <= M; i ++) {
        int j = rand() % i + 1;
        swap(e[i], e[j]);
    }
    printf("%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        printf("%d %d %d %d\n", e[i].u, e[i].v, e[i].t, e[i].w);
    }
    int s = 1 + rand() % 100;
    int t = N - rand() % 100;
    printf("%d %d\n", a[s], a[t]);
    return 0;
}