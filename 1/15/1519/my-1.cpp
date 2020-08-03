#include <bits/stdc++.h>

using namespace std;

int m, n, a[32];

int main() {
    scanf("%d", &m);
    for (n = 0; m; m -= a[n]) {
        a[++ n] = m + 1 >> 1;
    }
    printf("%d\n", n);
    for (int i = n; i >= 1; i --) {
        printf("%d%c", a[i], i > 1 ? ' ' : '\n');
    }
    return 0;
}