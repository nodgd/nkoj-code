#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 100000;
    int T = 100000;
    int K = T - rand() % (T / 5);
    printf("%d %d\n", N, K);
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1;
        if (i > N * 0.50) j = rand() % 4 + 1;
        if (i > N * 0.75) j = (rand() << 15 | rand()) % (i - 1) + 1;
        int s = (rand() << 15 | rand()) % T + 1;
        int t = (rand() << 15 | rand()) % T + 1;
        if (i > N * 0.25 && i <= N * 0.50) t = T / 2 + rand() % 1001 - 500;
        printf("%d %d %d %d\n", i, j, s, t);
    }
    return 0;
}