#include <cstdio>

using namespace std;

int power_mod(int a, int b, int p) {
    int c = 1;
    a %= p;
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
    int a, b, c;
    scanf("%d %d %d\n", &a, &b, &c);
    printf("%d\n", power_mod(a, b, c));
    return 0;
}