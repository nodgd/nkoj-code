#include <bits/stdc++.h>

using namespace std;

int a[100000 + 5];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int N = 100000;
    int M = 50000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j];
        a[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        swap(a[i], a[j]);
    }
    for (int i = 1; i <= M; i ++) {
        printf("%d%c", a[i], i < M ? ' ' : '\n');
    }
    return 0;
}