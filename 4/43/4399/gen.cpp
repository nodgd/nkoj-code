#include <bits/stdc++.h>

using namespace std;

bool is_prime(int x) {
    for (int i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data20.in", "w", stdout);
    int n = 998998;
    int k = 3000000;
    k = (rand() << 15 | rand()) % (k / 3) + (k / 3 * 2) + 1;
    for (int i = 1; i <= n; i ++) {
        char x = rand() % 10 + '0';
        while (x < '5' && i == 1) {
            x = rand() % 10 + '0';
        }
        printf("%c", x);
    }
    int P;
    do {
        P = (rand() << 15 | rand()) % 10000000;
        P += 1e9;
    } while (!is_prime(P));
    printf(" %d %d\n", k, P);
    return 0;
}