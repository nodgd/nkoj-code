#include <bits/stdc++.h>

using namespace std;

int N, K, a[55];
long long c[55][55];

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    int l = lower_bound(a + 1, a + N + 1, a[K]) - a;
    int r = upper_bound(a + 1, a + N + 1, a[K]) - a;
    for (int i = 0; i <= N; i ++) {
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
        }
    }
    printf("%lld\n", c[r - l][K - l + 1]);
    return 0;
}