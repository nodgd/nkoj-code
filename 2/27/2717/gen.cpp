#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

set<int> e[MAX_N];
int fath[MAX_N];

int get_fath(int u) {
    return fath[u] == u ? u : fath[u] = get_fath(fath[u]);
}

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
        srand(x);
        for (int i = 1; i < 1e9; i += rand());
    }
    freopen("datax.in", "w", stdout);
    int N = 5000;
    int M = 500000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = rand() % 1000 + 1;
        if (i == 1 || i == N || rand() % 3 == 0) {
            a = 0;
        }
        printf("%d%c", a, i < N ? ' ' : '\n');
        fath[i] = a ? i : 0;
    }
    for (int i = 1; i <= M; i ++) {
        int u, v;
        while (true) {
            u = (rand() << 15 | rand()) % N + 1;
            v = (rand() << 15 | rand()) % N + 1;
            if (u != v && !e[u].count(v)) {
                break;
            }
        }
        int fu = get_fath(u);
        int fv = get_fath(v);
        int b = rand() % 1000 + 1;
        if (rand() % 3 == 0 && (fv == 0 || fv == 0 || fu != fv)) {
            b = 0;
            fath[fu] = fv;
        }
        e[u].insert(v);
        e[v].insert(u);
        printf("%d %d %d\n", u, v, b);
    }
    return 0;
}