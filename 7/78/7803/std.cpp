#include <bits/stdc++.h>

using namespace std;

int main() {
    int N, K, ans = 1e9, x;
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= i; j ++) {
            scanf("%d", &x);
            if ((i - j + 1) * j <= K) {
                ans = min(ans, x);
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}