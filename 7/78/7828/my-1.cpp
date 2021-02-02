#include <bits/stdc++.h>

using namespace std;

int main() {
    int T, a, b, t, ans;
    scanf("%d", &T);
    while (T --) {
        scanf("%d%d", &a, &b);
        ans = 0;
        while (b) {
            ans += a / b;
            t = a, a = b, b = t % a;
        }
        printf("%d\n", ans);
    }
    return 0;
}