#include <bits/stdc++.h>

using namespace std;

int main() {
    mt19937 Rand(time(0));
    int N = 1e6 - 1; 

    N = 1 << 19;

    int Q = 10000;
    freopen("8.in", "w", stdout);
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = Rand() % (i - 1) + 1;
        if (Rand() % 100 == 0) j = 1;

        j = i - 1;
        if (!(j & j - 1)) j = 1;

        int x = j == 1 ? 0 : N - j + 1;
        int y = i == 1 ? 0 : N - i + 1;
        printf("%d %d\n", x, y);
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int k = Rand() % 10000 + 1;
        k = i;
        printf("%d\n", k);
    }
    return 0;
}