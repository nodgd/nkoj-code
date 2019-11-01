#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    int N = 100000;
    int M = 16;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = (rand() << 15 | rand()) % (1 << M);
        printf("%d\n", x);
    }
    return 0;
}