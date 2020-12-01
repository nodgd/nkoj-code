#include <bits/stdc++.h>

using namespace std;

int a[3005];

int main() {
    srand(time(0));
    freopen("data/data10.in", "wb", stdout);
    int N = 3000;
    int M = 3000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int j = rand() % i + 1;
        a[i] = a[j], a[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        a[i] = rand() % N + 1;
        int x = rand() % 16;
        if (rand() % 2 && (a[i] | x) <= N) a[i] |= x;
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        do {
            x = rand() % N + 1;
            y = rand() % N + 1;
        } while (x == y);
        printf("%d %d\n", x, y);
    }
    return 0;
}