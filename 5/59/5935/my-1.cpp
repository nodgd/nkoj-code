#include <bits/stdc++.h>

using namespace std;

int main() {
    int N, T, c, t, ans = 1e9;
    scanf("%d%d", &N, &T);
    for (; N --; ) {
        scanf("%d%d", &c, &t);
        ans = ans > c && t <= T ? c : ans;
    }
    if (ans < 1e9) {
        printf("%d\n", ans);
    } else {
        printf("TLE\n");
    }
    return 0;
}