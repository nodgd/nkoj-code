#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("4.in", "w", stdout);
    int N = 1e6;
    int Q = 1e6;
    int A = 1e6;
    printf("%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % (A + A + 1) - A;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        if (l > r) swap(l, r);
        printf("%d %d\n", l, r);
    }
    return 0;
}