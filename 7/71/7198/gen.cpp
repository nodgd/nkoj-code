#include <bits/stdc++.h>

using namespace std;

int N, K, A;
int a[55];

int main() {
    srand(time(0));
    freopen("data/data7.in", "w", stdout);
    N = 50;
    A = 100;
    K = N / 2 + rand() % (N / 2) - rand() % (N / 2);
    for (int i = 1; i <= N; i ++) {
        a[i] = rand() % A + 1;
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N * 1; i ++) {
        int j = rand() % N + 1;
        a[j] = a[K];
    }
    random_shuffle(a + 1, a + 1 + N);
    printf("%d %d\n", N, K);
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}