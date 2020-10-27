#include <bits/stdc++.h>

using namespace std;

int main() {
    int a, b, c = 1, p;
    scanf("%d%d%d", &a, &b, &p);
    printf("%d^%d mod %d=", a, b, p);
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % p : c;
        a = 1ll * a * a % p;
    }
    printf("%d\n", c);
    return 0;
}