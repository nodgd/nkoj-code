#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    int N = 5;
    int C = 1 << 2;
    // int N = 456789;
    printf("%d\n", N);
    for (int i = 0; i < 1e9; i += rand());
    for (int i = 1; i <= N; i ++) {
        int x = rand() << 15 | rand();
        x &= C - 1;
        printf("%d%c", x << 6, i < N ? ' ' : '\n');
    }
    return 0;
}