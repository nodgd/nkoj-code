#include <bits/stdc++.h>

using namespace std;

int T, D, f[30005];

int main() {
    scanf("%d%d",&T, &D);
    if (T > D) T = D;
    if (T <= 300) {
        for (int i = 1; i <= D; i ++) f[i] = 1e9;
        for (int i = T; i >= 1; i --) {
            for (int d = D; d >= i; d --) {
                for (int s = 1; s * i <= d && s * s <= f[d]; s ++) {
                    f[d] = min(f[d], f[d - s * i] + s * s);
                }
            }
        }
        printf("%d\n", f[D]);
    } else {
        int ans = 0;
        while (D) {
            double w = T * (T + 1.0) * (T * 2 + 1.0) / 6;
            int s = ceil(D / w);
            ans += s * s;
            D -= s * T;
            if (-- T > D) T = D;
        }
        printf("%d\n", ans);
    }
    return 0;
}