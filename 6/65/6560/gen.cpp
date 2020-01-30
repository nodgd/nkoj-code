#include <bits/stdc++.h>

using namespace std;

int a[100 + 5];

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data1.in", "w", stdout);
    int T = 100;
    int N = 100000 - T;
    printf("%d\n", T);
    a[1] = N;
    for (int i = 2; i <= T; i ++) {
        a[i] = (rand() << 15 | rand()) % N + 1;
    }
    sort(a + 1, a + 1 + T);
    for (int i = 1; i <= T; i ++) {
        int n = a[i] - a[i - 1] + 1;
        printf("%d\n", n);
    }
    return 0;
}