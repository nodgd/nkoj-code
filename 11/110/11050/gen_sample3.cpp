#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(22);


int main() {
    freopen("expert3.in", "w", stdout);
    int N = 100;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int s = Rand() % 3 > 0;
        printf("%d%c", s, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int p = Rand() % 10 + 11;
        printf("%d%c", p, i < N ? ' ' : '\n');
    }
    return 0;
}