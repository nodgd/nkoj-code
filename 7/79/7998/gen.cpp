#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 500000;
    int M = 500000;
    printf("%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        r = min(r, l + i / 3 + 1);
        // r = min(r, l + 100);
        if (i == M) l = 1, r = N;
        printf("%d %d\n", l, r);
    }
    return 0;
}