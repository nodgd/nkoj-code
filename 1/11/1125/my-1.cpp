#include <cstdio>

using namespace std;

int gcd(int x, int y) {
    return y ? gcd(y, x % y) : x;
}

int main() {
    int x, y, ans = 0;
    scanf("%d%d", &x, &y);
    for (int a = x; a <= y; a += x) {
        if (y % a == 0 && gcd(a, x * y / a) == x) {
            ans ++;
        }
    }
    printf("%d\n", ans);
    return 0;
}