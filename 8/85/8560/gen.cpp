#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());

    int N = 1e5;
    int K = 1e8;
    K = K * (1.0 * rand() / RAND_MAX);
    int A = 1e8;
    printf("%d %d\n", N, K);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % A + 1;
        printf("%d\n", a);
    }
    return 0;
}