#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

bool is_prime(i64 x) {
    if (x < 2) {
        return false;
    }
    for (i64 i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int T = 50;
    i64 N = 10000000000ll;
    printf("%d\n", T);
    while (T --) {
        i64 a = 0, m = 0;
        for (int i = 1; i <= 4; i ++) {
            a = a << 15 ^ rand();
            m = m << 15 ^ rand();
        }
        m = m % N + 1;
        a = a % (m - 1) + 1;
        // if (!is_prime(m)) {
        //     T ++;
        //     continue;
        // }
        printf("%lld %lld\n", a, m);
    }
    return 0;
}