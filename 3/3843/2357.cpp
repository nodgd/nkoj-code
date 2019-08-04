#include <cstdio>
#include <cstdlib>
#include <ctime>

using namespace std;

typedef long long i64;

int main() {
    freopen("2357.in", "r", stdin);
    freopen("2357.out", "w", stdout);
    i64 n, ans = 0x7fffffffffffffff;
    scanf("%lld", &n);
    for (i64 a = 1; a < n * 2; a *= 2) {
        for (i64 b = 1; a * b < n * 3; b *= 3) {
            for (i64 c = 1; a * b * c < n * 5; c *= 5) {
                for (i64 d = 1, t; (t = a * b * c * d) < n * 7; d *= 7) {
                    ans = t >= n && ans > t ? t : ans;
                }
            }
        }
    }
    printf("%lld\n", ans);

    const int mem = 240 << 20;
    static char _[mem];
    while (clock() < 950) {
        int i = (rand() << 15 | rand()) % mem;
        _[i] = rand();
    }
    fclose(stdin);
    fclose(stdout);
    printf("%s", _);
    return 0;
}