#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 200000 + 5;

int N;
i64 a[MAX_N], b[MAX_N];
i64 ans;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%lld", &a[i]);
        i64 x = a[i], y = 0;
        for (; x; x /= 10) y += x % 10;
        ans += y * N * 2;
    }
    for (i64 c = 10; c <= 1e15; c *= 10) {
        for (int i = 1; i <= N; i ++) {
            b[i] = a[i] % c;
        }
        sort(b + 1, b + 1 + N);
        for (int i = 1, j = N; i <= N; i ++) {
            for (; j >= 1 && b[i] + b[j] >= c; j --);
            ans -= (N - j) * 9;
        }
    }
    printf("%lld\n", ans);
    return 0;
}