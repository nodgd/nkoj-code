#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax1.in", "w", stdout);
    int N, M;
    N = 8;
    M = 5;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % N + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        int a = (rand() << 15 | rand()) % N + 1;
        int b = (rand() << 15 | rand()) % N + 1;
        if (l > r) swap(l, r);
        if (a > b) swap(a, b);
        printf("%d %d %d %d\n", l, r, a, b);
    }
    return 0;
}