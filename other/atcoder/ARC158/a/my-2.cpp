#include <bits/stdc++.h>

using namespace std;

int T;
long long a[3], ans;
int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%lld%lld%lld", &a[0], &a[1], &a[2]);
        sort(a, a + 3);
        if ((a[1] - a[0]) % 2 || (a[2] - a[1]) % 2) {
            printf("-1\n");
            continue;
        }
        a[1] -= a[0];
        a[2] -= a[0];
        if ((a[1] + a[2]) % 6) {
            printf("-1\n");
        } else {
            if (a[1] * 2 < a[2]) {
                a[1] = a[2] - a[1];
            }
            printf("%lld\n", (a[1] + a[2]) / 6);
        }
    }
    return 0;
}