#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
int a[MAX_N];
long long f[305], mx[305];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    long long ans = -1e18;
    for (int k = 1; k <= M; k ++) {
        f[k] = -1e18;
        mx[k] = -1e18;
    }
    for (int i = 1; i <= N; i ++) {
        for (int k = M; k >= 1; k --) {
            f[k] = max(mx[k - 1], f[k]) + a[i];
            mx[k] = max(mx[k], f[k]);
        }
        ans = max(ans, f[M]);
    }
    printf("%lld\n", ans);
    return 0;
}