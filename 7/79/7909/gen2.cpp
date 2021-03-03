#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("data5.in", "w", stdout);
    for (int i = 0; i < 1e9; i += rand());
    int N = 1000;
    N -= rand() % 10;
    int M = 0;
    for (; M * (M + 1) >> 1 < N; M ++);
    M -= rand() % 4;
    M = max(M, 3);
    printf("%d %d\n", M, N);
    return 0;
}