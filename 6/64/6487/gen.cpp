#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data4.in", "w", stdout);
    int n = 100;
    printf("%d\n", n);
    int s = 0;
    for (int i = 1; i <= n; i ++) {
        int a = rand() % 100 + 1;
        s += a;
        printf("%d%c", a, i < n ? ' ' : '\n');
    }
    s = rand() % (s + s);
    printf("%d\n", s);
    return 0;
}