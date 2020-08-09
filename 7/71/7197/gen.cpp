#include <bits/stdc++.h>

using namespace std;


int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 3;
    int X = (1 << 3) - 1;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % X + 1;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    return 0;
}