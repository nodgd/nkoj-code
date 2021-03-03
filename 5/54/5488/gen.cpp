#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    int N = 100000;
    int K = 10;
    printf("%d %d %d\n", N, N - 1, K);
    for (int i = 2, j; i <= N; i ++) {
        if (i <= N * 0.25) j = i >> 1;
        else if (i <= N * 0.50) j = i - 1;
        else if (i <= N * 0.75) j = rand() % 5 + 1;
        else j = (rand() << 15 | rand()) % (i - 1) + 1;
        if (rand() % 2) {
            printf("%d %d\n", i, j);
        } else {
            printf("%d %d\n", j, i);
        }
    }
    return 0;
}