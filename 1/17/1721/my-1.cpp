#include <cstdio>

using namespace std;

int gcd(int x, int y) {
    return y ? gcd(y, x % y) : x;
}

int main() {
    int n, a, b;
    scanf("%d%d", &n, &a);
    for (int i = 2; i <= n; i ++) {
        scanf("%d", &b);
        printf("%d ", gcd(a, b));
        a = b;
    }
    printf("\n");
    return 0;
}