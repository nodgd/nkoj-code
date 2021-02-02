#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    freopen("data/data5.in", "w", stdout);
    int N = 1000000;
    int M = 20;
    int P = 998244353;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % (1 << M);
        int b = (rand() << 15 | rand()) % P;
        printf("%d %d\n", a, b);
    }
    return 0;
}