#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("data/data3.in", "w", stdout);
    int T = 40;
    static int n[45];
    for (int i = 1; i < T; i ++) {
        n[i] = (rand() << 5 | rand()) % 1000000 + 1;
    }
    n[T] = 1000000;
    sort(n + 1, n + 1 + T);
    printf("%d\n", T);
    for (int i = 1; i <= T; i ++) {
        int m = n[i] - n[i - 1];
        m -= ~m & 1;
        m = i << 1 | 1;
        printf("%d\n", m);
    }
    return 0;
}