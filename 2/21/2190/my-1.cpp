#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, a[MAX_N], b[32];
long long ans;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    ans = 0;
    for (int i = N; i >= 1; i --) {
        int t = a[i];
        for (int j = 30; j >= 0; j --) {
            if (t >> j & 1) {
                if (!b[j]) {
                    b[j] = t;
                    break;
                } else {
                    t ^= b[j];
                }
            }
        }
        if (!t) ans += a[i];
    }
    printf("%lld\n", ans);
    return 0;
}