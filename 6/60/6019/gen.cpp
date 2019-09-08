#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    int N = 6666;
    // int N = 456789;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x = rand() << 15 | rand();
        x &= (1 << 20) - 1;
        printf("%d%c", x, i < N ? ' ' : '\n');
    }
    return 0;
}