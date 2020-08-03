#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    int N = 500000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % N + 1;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    return 0;
}