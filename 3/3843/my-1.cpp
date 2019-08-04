#include <cstdio>

using namespace std;

typedef long long i64;

int main() {
    i64 n, ans = 0x7fffffffffffffff;
    scanf("%lld", &n);
    int x = 0;
    for (i64 a = 1; a < n * 2; a *= 2) {
        for (i64 b = 1; a * b < n * 3; b *= 3) {
            for (i64 c = 1; a * b * c < n * 5; c *= 5) {
                for (i64 d = 1, t; (t = a * b * c * d) < n * 7; d *= 7) {
                    x ++;
                    ans = t >= n && ans > t ? t : ans;
                }
            }
        }
    }
    printf("x = %d\n", x);
    printf("%lld\n", ans);
    return 0;
}