#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    for (int i = 1; i <= 1e9; i += rand());
    int N = 20;
    int A = 20;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % (A << 1 | 1) - A;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    return 0;
}