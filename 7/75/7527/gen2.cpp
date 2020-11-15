#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N, M, id[MAX_N];
set<int> es[MAX_N];

int main(int argc, char* argv[]) {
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
    }
    for (int i = 1; i < 1e9; i += rand());
    FILE *f = fopen("datax.in", "w");
    N = 1000000 - 5;
    M = 1000000;
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        id[i] = id[j], id[j] = i;
    }
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int u, v;
        do {
            if (i < N) {
                u = i + 1;
                v = (rand() << 15 | rand()) % i + 1;
            } else {
                u = (rand() << 15 | rand()) % N + 1;
                v = (rand() << 15 | rand()) % N + 1;
            }
        } while (es[u].count(v) || u == v);
        fprintf(f, "%d %d\n", id[u], id[v]);
        es[u].insert(v);
        es[v].insert(u);
    }
    return 0;
}