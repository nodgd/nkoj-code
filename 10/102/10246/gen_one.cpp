#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(time(0));

int main() {
    int N = 300;
    int M = 300;
    // (Rand() & 1 ? N : M) -= Rand() % 5;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            char c = Rand() % 2 ? 'Y' : 'X';
            printf("%c", c);
        }
        printf("\n");
    }
    return 0;
}