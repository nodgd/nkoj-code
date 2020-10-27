#include <bits/stdc++.h>

using namespace std;

int main() {
    int a, b, c, n;
    const int x = 23, y = 28, z = 33;
    for (int T = 1; scanf("%d%d%d%d", &a, &b, &c, &n) && ~a && ~b && ~c && ~n; T ++) {
        a = (a - n + 23232323) % x;
        b = (b - n + 28282828) % y;
        c = (c - n + 33333333) % z;
        for (int k = 1; ++ k; ) {
            if (k % x == a && k % y == b && k % z == c) {
                printf("Case %d: the next triple peak occurs in %d days.\n", T, k);
                break;
            }
        }
    }
    return 0;
}