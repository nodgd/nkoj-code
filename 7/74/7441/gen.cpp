#include <bits/stdc++.h>

using namespace std;

int a[1000000 + 5];

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    for (int i = 1; i < 1e9; i += rand());
    int N = 1000000;
    int P = 998244353;
    P = (rand() << 15 | rand()) % (P - 5) + 5;
    printf("%d %d\n", N, P);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j], a[j] = i;
    }
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        swap(a[i], a[j]);
    }
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1;
        if (i > N * 0.50) j = i - 1 - rand() % 10;
        if (i > N * 0.75) j = (rand() << 15 | rand()) % (i - 1) + 1;
        j = min(i - 1, max(1, j));
        printf("%d %d\n", a[i], a[j]);
    }
    return 0;
}