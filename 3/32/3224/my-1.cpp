#include <bits/stdc++.h>

using namespace std;

int main() {
    long long n, k, a, b;
    scanf("%lld", &n);
    k = n >> 1;
    if (~n & 1) {
        a = k * (k - 1) + 1;
        b = k * k * 3;
    } else {
        a = k + 2;
        b = (k * 2 + 5) * k + 1;
    }
    printf("%lld\n", b - a);
    return 0;
}