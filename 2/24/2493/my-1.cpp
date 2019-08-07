#include <cstdio>

using namespace std;

int power_mod(int a, int b, int p) {
    int c = 1;
    while (b) {
        if (b & 1) {
            c = 1ll * c * a % p;
        }
        a = 1ll * a * a % p;
        b >>= 1;
    }
    return c;
}

int main() {
    int n, m, k, x, ans;
    scanf("%d%d%d%d", &n, &m, &k, &x);
    ans = (1ll * power_mod(10, k, n) * m + x) % n;
    printf("%d\n", ans);
    return 0;
}