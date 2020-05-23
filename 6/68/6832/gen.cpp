#include <bits/stdc++.h>

using namespace std;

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
        for (int i = 0; i < 1e9; i += rand());
    }
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 4;
    int M = 5;
    int Q = 4;
    int X = 8;
    printf("%d %d\n", N, M);
    map<pair<int,int>, int> e;
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        z = (rand() << 15 | rand()) % X;
        do {
            x = (rand() << 15 | rand()) % N + 1;
            y = (rand() << 15 | rand()) % N + 1;
            if (i < N) {
                x = i + 1;
                y = (rand() << 15 | rand()) % i + 1;
            }
            swap(x, x > y ? y : x);
        } while (x == y || e.count(make_pair(x, y)));
        printf("%d %d %d\n", x, y, z);
        e[make_pair(x, y)] = i < N;
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int op = rand() % 3 + 1, x, y;
        op += op == 1 && e.size() == N * (N - 1) >> 1;
        op -= op == 2 && e.size() < N;
        if (op == 1) {
            do {
                x = (rand() << 15 | rand()) % N + 1;
                y = (rand() << 15 | rand()) % N + 1;
                swap(x, x > y ? y : x);
            } while (x == y || e.count(make_pair(x, y)));
            int z = (rand() << 15 | rand()) % X;
            printf("%d %d %d %d\n", op, x, y, z);
            e[make_pair(x, y)] = 0;
        } else if (op == 2) {
            do {
                x = (rand() << 15 | rand()) % N + 1;
                y = (rand() << 15 | rand()) % N + 1;
                swap(x, x > y ? y : x);
            } while (x == y || !e.count(make_pair(x, y)) || e[make_pair(x, y)] == 1);
            printf("%d %d %d\n", op, x, y);
            e.erase(make_pair(x, y));
        } else {
            do {
                x = (rand() << 15 | rand()) % N + 1;
                y = (rand() << 15 | rand()) % N + 1;
                swap(x, x > y ? y : x);
            } while (x == y);
            printf("%d %d %d\n", op, x, y);
        }
    }
    return 0;
}