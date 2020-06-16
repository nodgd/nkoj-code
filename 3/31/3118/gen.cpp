#include <bits/stdc++.h>

using namespace std;

int a[1000005];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data5.in", "w", stdout);
    int N = 200000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j];
        a[j] = i;
    }
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = max(1, i - 1 - rand() % 5);
        if (i > N * 0.50) j = N * 0.3 + rand() % 3;
        if (i > N * 0.75) j = (rand() << 15 | rand()) % (i - 1) + 1;
        j = (rand() % 5) * N * 0.15 + 1;
        j = min(i - 1, max(1, j));
        printf("%d %d\n", a[i], a[j]);
    }
    return 0;
}