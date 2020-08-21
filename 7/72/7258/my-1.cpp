#include <bits/stdc++.h>

using namespace std;

int main() {
    long long N, ans_cnt = 0, ans_max = 0;
    long long x[] = {3, 5, 17, 257, 65537};
    scanf("%lld", &N);
    for (int s = 0; s < 1 << 5; s ++) {
        long long t = 1;
        for (int i = 0; i < 5; i ++) {
            if (s >> i & 1) {
                t *= x[i];
            }
        }
        for (; t <= N; t *= 2) {
            ans_cnt ++;
            ans_max = max(ans_max, t);
        }
    }
    printf("%lld %lld\n", ans_cnt, ans_max);
    return 0;
}