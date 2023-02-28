#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(time(0));

int main() {
    int N = 3000;
    int M = 3000;
    int K = 1;
    int A = 1e5;
    printf("%d %d %d\n", N, M, K);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            int x = Rand() % A + 1;
            printf("%d%c", x, i < M ? ' ' : '\n');
        }
    }
    return 0;
}