#include <bits/stdc++.h>

using namespace std;

bool is_prime(int x) {
    if (x < 2 || x > 2 && (~x & 1)) return 0;
    for (int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) return 0;
    }
    return 1;
}

int main() {
    for (int x = 1e9, i = 0; i <= 12; x ++) {
        if (is_prime(x)) {
            printf("%d,", x);
            i ++;
        }
    }
    return 0;
}