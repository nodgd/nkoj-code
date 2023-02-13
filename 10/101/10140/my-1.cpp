#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 400 + 5;

int N, a[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    auto run = [] (int x, int off = 0) {
        int y = 0;
        for (int i = 1; i <= N; i ++) {
            if (x >= a[i] && off) {
                off --;
            } else {
                y += x / a[i];
                x %= a[i];
            }
        }
        return x ? INT_MAX : y;
    };
    int ans = INT_MAX;
    for (int i = N; i > 1; i --) {
        int k = a[i - 1] / a[i];
        for (int j = N; j >= 1; j --) {
            int x = a[i] * k + a[j];
            if (run(x) > k + 1) {
                ans = min(ans, x);
            }
        }
    }
    for (int tmp; tmp = ans; ) {
        for (int i = 2; 1ll * i * i <= ans; i ++) {
            int x = ans / i;
            for (int j = 1; j <= N; j ++) {
                if (run(x) > run(x, 1)) {
                    ans = x;
                    break;
                }
            }
            if (tmp != ans) break;
        }
        if (tmp == ans) break;
    }
    printf("%d\n", ans == INT_MAX ? -1 : ans);
    return 0;
}
