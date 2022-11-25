#include <bits/stdc++.h>

using namespace std;

bool is_prime(int x) {
    if (x < 2 || x > 2 && (~x & 1)) {
        return false;
    }
    for (long long i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}
long long power_mod(long long a, long long b, long long p) {
    long long c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % p;
        a = 1ll * a * a % p;
    }
    return c;
}

int main() {
    long long p = 999999222;
    for (p |= 1; ; p += 2) {
        if (is_prime(p)) {
            break;
        }
    }
    printf("%lld\n", p);
    long long b = 29;
    long long c = power_mod(b, p - 2, p);
    printf("%lld\n%lld\n", b, c);
    return 0;
}