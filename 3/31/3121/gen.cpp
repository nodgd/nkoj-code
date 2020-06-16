#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 200000;
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1 - rand() % 5;
        if (i > N * 0.50) j = rand() % 4 + 1;
        if (i > N * 0.75) j = (rand() << 15 | rand()) % (i - 1) + 1;
        j = (rand() << 15 | rand()) % (i - 1) + 1;

        j = max(1, min(i - 1, j));
        printf("%d %d\n", i, j);
    }
    return 0;
}