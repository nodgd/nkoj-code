#include <bits/stdc++.h>

using namespace std;

inline int get_gcd(int a, int b) {
    for (int t; b; t = a, a = b, b = t % a);
    return a;
}

int main() {
    int T, a, b, x, y, t;
    scanf("%d", &T);
    while (T --) {
        scanf("%d%d%d%d", &a, &b, &x, &y);
        a = abs(a), b = abs(b), x = abs(x), y = abs(y);
        t = get_gcd(a, b);
        if (x % t || y % t) {
            printf("N\n");
        } else {
            a /= t, b /= t, x /= t, y /= t;
            if ((a + b & 1) || !(x + y & 1)) {
                printf("Y\n");
            } else {
                printf("N\n");
            }
        }
    }
    return 0;
}