#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x4822 * 4822);

int main() {
    int N = 18;
    int M = 18;
    int V = 1e6;


    freopen("1.in", "w", stdout);
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int m = Rand() % (M - 1) + 2;
        int v = Rand() % (V << 1 | 1) - V;
        printf("%d %d\n", m, v);
    }
    return 0;
}