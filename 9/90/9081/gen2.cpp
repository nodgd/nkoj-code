#include <bits/stdc++.h>

using namespace std;

int main() {
    mt19937 Rand(time(0));

    freopen("datax.in", "w", stdout);
    int T = 1;
    printf("%d\n", T);
    int N = 200000;
    printf("%d\n", N);
    int h = 33516;
    for (int i = 1; i <= N; i ++) {
        // h = ceil(sqrt((N - 1.0) * (N - 1.0) - 1.0 * (N - i) * (N - i))) + 1;
        printf("%d%c", h, i < N ? ' ' : '\n');
        h += Rand() % min(N - h + 1, 100);
    }
    return 0;
}