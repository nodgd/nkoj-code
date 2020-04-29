#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const i64 P = 100000007;

i64 n, a0, x, y, an;

int main() {
    cin >> n >> a0 >> x >> y;
    if (x == 0) {
        if (n == 0) {
            an = a0 % P;
        } else {
            an = y % P;
        }
    } else {
        i64 u = 1, v = 0;
        while (n) {
            if (n & 1) {
                v = (v * x + y) % P;
                u = u * x % P;
            }
            y = (y * x + y) % P;
            x = x * x % P;
            n >>= 1;
        }
        an = (a0 * u + v) % P;
    }
    cout << an << endl;
    return 0;
}