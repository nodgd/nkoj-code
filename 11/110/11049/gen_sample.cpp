#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(1);

int main() {
    freopen("special2.in", "w", stdout);
    int N = 1000;
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = Rand() % (i - 1) + 1;
        printf("%d%c", j, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        int j = Rand() % 2;
        printf("%d%c", j, i < N ? ' ' : '\n');
    }
    return 0;
}