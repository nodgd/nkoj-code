#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    for (int i = 1; i < 1e9; i += rand());
    int N = 5;
    int M = 5;
    int A = 7;
    printf("%d %d 0 0 1000000000\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = rand() % A + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int k = rand() % N;
        int l = rand() % N;
        int r = rand() % N;
        int x = rand() % (A + 1);
        printf("%d %d %d %d\n", k, l, r, x);
    }
    return 0;
}