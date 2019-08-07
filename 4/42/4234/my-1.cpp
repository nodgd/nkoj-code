#include <cstdio>

using namespace std;

const int P = 1000000007;

long long power_mod(long long a, long long b) {
    long long c = 1;
    while (b) {
        if (b & 1) {
            c = a * c % P;
        }
        a = a * a % P;
        b >>= 1;
    }
    return c;
}

int main() {
    long long n, ans;
    scanf("%lld", &n);
    ans = n ? (2 * power_mod(4, n - 1) + power_mod(2, n - 1)) % P : 1;
    printf("%lld\n", ans);
    return 0;
}