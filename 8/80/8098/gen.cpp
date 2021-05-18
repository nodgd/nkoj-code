#include <bits/stdc++.h>

using namespace std;

int __, N, M, A;

int main(int argc, char* argv[]) {
    assert(argc == 2);
    __ = atoi(argv[1]);
    srand(__);
    static char fn[100];
    sprintf(fn, "data/data%d.in", __);
    freopen(fn, "w", stdout);

    N = __ <= 2 ? 1 :
        __ <= 3 ? 1e3 :
        __ == 6 ? 1e5 :
        5e5;
    M = __ <= 1 ? 1 : 
        __ <= 3 ? 1e3 :
        __ == 6 ? 1e5 :
        5e5;
    A = __ == 3 ? 1e3 : 1e6;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % A + 1;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int op = rand() % 2 + 1;
        if (N == 1) op = i % 2 + 1;
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        if (l > r) swap(l, r);
        if (i > M * 0.5 && op == 1) {
            r = min(N, l + rand() % 20);
        }
        if (__ == 4) l = 1, r = N;
        if (__ == 5) l = r = (rand() << 15 | rand()) % N + 1;
        int x = (rand() << 15 | rand()) % A + 1;
        if (op == 1) {
            printf("%d %d %d %d\n", op, l, r, x);
        } else {
            printf("%d %d %d\n", op, l, r);
        }
    }
    return 0;
}