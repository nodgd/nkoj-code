#include <cstdio>

using namespace std;

int main() {
    long long e9 = 1000000000ll;
    printf("2 1 1\n");
    printf("%lld %lld 1\n", e9, e9);
    long long m = e9 * e9 / 2;
    long long a = 100000000;
    long long b, c, v;
    int cnt = 20;
    for (long long b = 1; b <= e9; b ++) {
        c = (0ull - 1) / (m / b) + 1;
        if (c > a) {
            break;
        }
        v = m / b * c;
        if (v > 0 && v < a && cnt --) {
            printf("%lld %lld %lld %lld\n", a, b, c, v);
        }
        if (!cnt) {
            break;
        }
    }
    return 0;
}