#include <bits/stdc++.h>

using namespace std;

mt19937 Rand((random_device())());

int main() {
    int N = 10;
    int Q = 10;
    printf("%d %d\n", N, Q);
    for (int i = 2; i <= N; i ++) {
        int j = i - 1;
        printf("%d %d\n", j, i);
    }
    printf("\n");
    for (int i = 1; i <= Q; i ++) {
        int op = Rand() % 2 + 1;
        int x = Rand() % (op == 1 ? N : N - 1) + 1;
        printf("%d %d\n", op, x);
    }
    return 0;
}