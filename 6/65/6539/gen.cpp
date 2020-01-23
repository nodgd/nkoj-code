#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data102.in", "w", stdout);
    int n = 100000 - rand() % 10000;
    int A = 1000000000;
    printf("%d\n", n);
    for (int i = 1; i <= n; i ++) {
        int a = (rand() << 15 | rand()) % (A + 1);
        printf("%d%c", a, i < n ? ' ' : '\n');
    }
    return 0;
}