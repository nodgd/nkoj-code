#include <bits/stdc++.h>

using namespace std;

int main() {
    int n, p, x;
    scanf("%d%d", &n, &p);
    for (x = 0; x < p && 1ll * x * x % p != n; x ++);
    if (x == p) {
        printf("MeiYou\n");
    } else {
        printf("%d ", x);
        for (x ++; 1ll * x * x % p != n; x ++);
        printf("%d\n", x);
    }
    return 0;
}