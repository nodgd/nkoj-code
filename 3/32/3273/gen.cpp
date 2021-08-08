#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 100000;
    int M = 100000;
    printf("%d %d %d\n", N, N, M);
    static int a[100000 + 5];
    for (int i = 1; i <= N; i ++) {
        a[i] = (rand() << 15 | rand()) % N + 1;
        if (i > N / 10) a[i] = a[rand() % (N / 10) + 1];
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        printf("%d %d\n", l, r);
    }
    return 0;
}