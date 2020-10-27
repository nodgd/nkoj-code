#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("data/data4.in", "w", stdout);
    int N = 1000000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 5 ^ rand()) & 0xffff;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    return 0;
}