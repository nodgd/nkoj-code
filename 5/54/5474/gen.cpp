#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    for (int i = 1; i < 1e9; i += rand());
    int N = 100000;
    int M = 100000;
    int X = 100001;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % X;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        if (i << 1 <= M) {
            int p = (rand() << 15 | rand()) % N + 1;
            int x = (rand() << 15 | rand()) % X;
            printf("%d %d %d\n", 0, p, x);
        } else {
            int pl = (rand() << 15 | rand()) % N + 1;
            int pr = (rand() << 15 | rand()) % N + 1;
            swap(pl, pl > pr ? pr : pl);
            int x = (rand() << 15 | rand()) % X;
            int d = (rand() << 15 | rand()) % M;
            printf("%d %d %d %d %d\n", 1, pl, pr, x, d);
        }
    }
}