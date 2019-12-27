#include <bits/stdc++.h>

using namespace std;

int decom(long long x) {
    int cnt = 0;
    for (long long i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            for (cnt ++; x % i == 0; x /= i);
        }
    }
    return cnt + (x > 1);
}

long long run(long long y, long long k) {
    y = y - y % 60 + 2019 % 60;
    for (; k; y += 60) {
        if (decom(y) < 3) {
            // cout << y << endl;
            k --;
        }
    }
    return y;
}

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data6.in", "w", stdout);
    long long Y = 1000ll;
    long long k = 5;
    while (true) {
        long long y = 0;
        y = y << 15 | rand();
        y = y << 15 | rand();
        y = y << 15 | rand();
        y = y << 15 | rand();
        y = y % (Y / 2) + 1 + (Y / 2);
        long long yy = run(y, k);
        if (yy > y + 60 * (k + 1)) {
            printf("%lld %lld\n", y, k);
            break;
        }
    }
    return 0;
}