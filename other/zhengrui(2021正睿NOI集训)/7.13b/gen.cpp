#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 2000;
    int Q = N + 1 >> 1;
    int A = 20;
    printf("%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % A + 1;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int p = (rand() << 15 | rand()) % N + 1;
        int C = (N - p + 2 >> 1);
        int c = (rand() << 15 | rand()) % (C + 1);
        p = 1, c = i;
        printf("%d %d\n", p, c);
    }
    return 0;
}