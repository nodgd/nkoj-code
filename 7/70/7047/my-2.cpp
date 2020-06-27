#include <bits/stdc++.h>

using namespace std;

int main() {
    long long x, n, p, k = 0;
    scanf("%lld%lld", &n, &p);
    for (x = 0; x <= p; x ++) {
        if (x * x % p == n) {
            printf("%d ", x);
            if (++ k == 2) {
                break;
            }
        }
    }
    if (k == 0) {
        printf("MeiYou");
    }
    return 0;
}