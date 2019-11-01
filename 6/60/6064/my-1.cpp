#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

i64 N, ans[200];
int cnt;

int main() {
    scanf("%lld", &N);
    for (i64 n = max(1ll, N - 189); n <= N; n ++) {
        i64 s = n;
        for (i64 x = n; x; x /= 10) {
            s += x % 10;
        }
        if (s == N) {
            ans[++ cnt] = n;
        }
    }
    printf("%d\n", cnt);
    for (int i = 1; i <= cnt; i ++) {
        printf("%lld\n", ans[i]);
    }
    return 0;
}