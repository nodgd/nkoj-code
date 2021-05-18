#include <bits/stdc++.h>

using namespace std;

const int P = 999999001;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    for (int g = 3; ; g ++) {
        int ok = 1;
        for (int i = 2; i <= 37 && ok; i ++) {
            if ((P - 1) % i == 0) {
                int t = power_mod(g, (P - 1) / i);
                ok &= t != 1;
            }
        }
        if (ok) {
            printf("%d\n", g);
            break;
        }
    }
    return 0;
}