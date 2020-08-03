#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int M, N, a[MAX_N];
long long s, t, ans;

int main() {
    scanf("%d%d", &M, &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        s += a[i];
    }
    s -= M;
    sort(a + 1, a + 1 + N);
    a[N + 1] = INT_MAX;
    for (int i = 1; i <= N; i ++) {
        long long x = s / (N - i + 1);
        long long c = s % (N - i + 1);
        if (a[i] >= x && a[N - c + 1] >= x + 1) {
            ans += (x + 1) * (x + 1) * c + x * x * (N - i + 1 - c);
            break;
        } else {
            ans += 1ll * a[i] * a[i];
            s -= a[i];
        }
    }
    printf("%lld\n", ans);
    return 0;
}