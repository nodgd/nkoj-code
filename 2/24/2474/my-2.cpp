#include <stdio.h>

using namespace std;

int N, cnt[20];

int main() {
    scanf("%d", &N);
    for (int i = 1, x = 0, a; i <= N; i ++) {
        scanf("%d", &a);
        x ^= a;
        for (int k = 0; k <= 16; k ++) {
            cnt[k] += x >> k & 1;
        }
    }
    long long ans = 0;
    for (int k = 0; k <= 16; k ++) {
        ans += (N + 1ll - cnt[k]) * cnt[k] << k;
    }
    printf("%lld\n", ans);
}