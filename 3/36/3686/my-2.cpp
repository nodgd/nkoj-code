#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
int a[MAX_N];
long long f[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int k = 1; k <= M; k ++) {
        long long mx = f[k - 1];
        f[k - 1] = -1e18;
        for (int i = k; i <= N; i ++) {
            long long tmp = f[i];
            f[i] = max(mx, f[i - 1]) + a[i];
            mx = max(mx, tmp);
        }
    }
    long long ans = -1e18;
    for (int i = M; i <= N; i ++) {
        ans = max(ans, f[i]);
    }
    printf("%lld\n", ans);
    return 0;
}