#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, a[MAX_N], b[MAX_N];
long long ans;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) scanf("%d", &a[i]);
    for (int i = 1; i <= N; i ++) scanf("%d", &b[i]);
    for (int i = 2, x = a[1] & -a[1]; i <= N; i ++) {
        if (x < (a[i] & -a[i]) && a[i] <= b[i] - x) a[i] += x, ans ++;
        ans += (b[i] - a[i]) / x, x = a[i] & -a[i];
    }
    printf("%lld\n", ans);
    return 0;
}