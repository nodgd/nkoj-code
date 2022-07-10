#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(time(0));
typedef long long i64;

int main() {
    for (int r = 1; r <= 1e9; r ++) {
        i64 x = r;
        i64 y = x * x;
        i64 x1 = sqrt((long double)(y - 1));
        i64 x2 = sqrt((long double)y);
        if (x1 != x - 1 || x2 != x) {
            printf("x=%d, x1=%d, x2=%d\n", x, x1, x2);
            break;
        }
    }
    return 0;
}