#include <bits/stdc++.h>

using namespace std;

int T, D, ans;

int main() {
    scanf("%d%d",&T, &D);
    while (D) {
        if (T > D) T = D;
        double w = T * (T + 1.0) * (T * 2 + 1.0) / 6;
        int s = ceil(D / w);
        ans += s * s;
        D -= s * T;
        T --;
    }
    printf("%d\n", ans);
    return 0;
}