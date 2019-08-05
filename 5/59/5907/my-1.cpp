#include <iostream>

using namespace std;

bool is_prime(long long x) {
    if (x < 2) {
        return false;
    }
    for (long long i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    long long n, m;
    cin >> n >> m;
    if (m % 2 == 1) {
        printf("sui shu da le!\n");
    } else if (m % 3 != 0) {
        if (n <= 3 && is_prime(3) && is_prime(3 + m) && is_prime(3 + m + m)) {
            printf("3\n");
        } else {
            printf("sui shu da le!\n");
        }
    } else {
        for (n += n % 2 == 0; ; n += 2) {
            if (is_prime(n) && is_prime(n + m) && is_prime(n + m + m)) {
                break;
            }
        }
        printf("%d\n", n);
    }
    return 0;
}