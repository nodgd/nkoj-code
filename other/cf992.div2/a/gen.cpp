#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data102.in", "w", stdout);
    int N = 100000 - rand() % 10000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % (N + N + 1) - N;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    return 0;
}