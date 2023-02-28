#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(123);

const int MAX_N = 300000 + 5;




int main() {
    int N = 300000;
    int M = 300000;
    int A = 300000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = Rand() % A + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int l = Rand() % N + 1;
        int r = Rand() % N + 1;
        if (l > r) swap(l, r);
        printf("%d %d\n", l, r);
    }
    return 0;
}