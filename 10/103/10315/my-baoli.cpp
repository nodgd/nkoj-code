#include <bits/stdc++.h>

using namespace std;

const int MAX_P = 1e7;

int T, P, x;
int a[MAX_P];

int main() {
    for (scanf("%d%d", &P, &T); T --; ) {
        scanf("%d", &x);
        a[0] = 1;
        for (int i = 1; i < P; i ++) {
            a[i] = 1ll * a[i - 1] * x % P;
        }
        a[P] = P;
        long long ans = 0;
        int mx = 1, cnt = 1;
        for (int i = 1; i <= P; i ++) {
            if (mx < a[i]) {
                ans += 1ll * mx * cnt;
                mx = a[i], cnt = 1;
                // printf("i=%d, mx=%d, ans=%lld\n", i, mx, ans);
            } else {
                cnt ++;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}