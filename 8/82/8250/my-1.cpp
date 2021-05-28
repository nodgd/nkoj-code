#include <bits/stdc++.h>

using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    for (; T --; ) {
        int x, y, a, b, ans = 0;
        scanf("%d%d", &x, &y);
        for (int a = 0; a <= x; a ++) {
            b = x - a;
            ans += (a | b) == y;
        }
        printf("%d\n", ans);
    }
    return 0;
}