#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N, a[MAX_N];
long long ans;

int main() {
    scanf("%d", &N);
    for (int i = N; i >= 1; i --) {
        if (3 * i - 1 <= N) {
            a[i] = a[i * 3 - 1] + 1;
        }
        ans += (1ll << a[i]) * (i * 2 - 1);
    }
    printf("%lld\n", ans);
    return 0;
}