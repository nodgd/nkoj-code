#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 200000;
    printf("%d\n", N);
    int x = (rand() << 15 | rand()) % (N / 4) + 1;
    x = 1;
    for (int i = 2; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % (i - 1) + 1;
        if (i > N / 4) j = i - 1 - rand() % 5;
        if (i > N / 2) j = x + (rand() % 7 == 0);
        printf("%d %d\n", i, j);
    }
    return 0;
}