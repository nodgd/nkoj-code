#include <bits/stdc++.h>

using namespace std;

bool is_prime(int x) {
    if (x < 2 || x > 2 && (~x & 1)) {
        return false;
    }
    for (int i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    mt19937 Rand(time(0));
    int P, t = 5e7;
    do {
        P = Rand() % t + 1e9;
    } while (!is_prime(P));
    printf("%d\n", P);
    return 0;
}