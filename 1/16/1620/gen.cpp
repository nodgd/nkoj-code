#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("data/data3.in", "w", stdout);
    int T, N, n;
    T = 10000;
    N = 3e7;
    printf("%d\n", T);
    for (int i = 1; i <= T; i ++) {
        int n = (rand() << 15 | rand()) % N + 1;
        printf("%d\n", n);
    }
    return 0;
}