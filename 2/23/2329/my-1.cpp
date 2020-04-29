#include <bits/stdc++.h>

using namespace std;

bool is_prime(int x) {
    if (x < 2) {
        return false;
    }
    for (int i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    int n, a, b;
    scanf("%d", &n);
    for (a = n; !is_prime(a); a --);
    for (b = n; !is_prime(b); b ++);
    printf("%d\n", b - a);
    return 0;
}