#include <cstdio>

using namespace std;

bool is_prime(int a) {
    if (a <= 1) {
        return false;
    }
    for (int i = 2; i * i <= a; i ++) {
        if (a % i == 0) {
            return false;
        }
    }
    return true;
}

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
    int a, p;
    while (scanf("%d%d", &p, &a) == 2 && a && p) {
        printf(!is_prime(p) && power_mod(a, p, p) == a ? "yes\n" : "no\n");
    }
    return 0;
}