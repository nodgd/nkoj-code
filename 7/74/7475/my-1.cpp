#include <bits/stdc++.h>

using namespace std;

int N, P;
int f[2][1 << 21 | 5];

int main() {
    scanf("%d%d", &N, &P);
    f[0][0] = 1;
    for (int i = 1; i < N; i ++) {
        int *f0 = f[~i & 1], *f1 = f[i & 1];
        for (int s = 0, tmp; s < 1 << i - 1; s ++) {
            tmp = f0[s], f0[s] = 0;
            for (int x = 0, t; x <= i; x ++) {
                t = (s << 1 | 1) >> x;
                t = t - 1 & t;
                t = (t << x + 1 | 1 << x | (s << 1 | 1) & (1 << x) - 1) >> 1;
                f1[t] += tmp, f1[t] -= f1[t] >= P ? P : 0;
                // printf("i=%d, s=%d, f0=%d, x=%d, t=%d, f1=%d\n", i, s, tmp, x, t, f1[t]);
            }
        }
    }
    int *f0 = f[~N & 1], *bc = f[N & 1];
    long long ans1 = 0, ans2 = 1;
    for (int s = 0; s < 1 << N - 1; s ++) {
        bc[s] = bc[s >> 1] + (s & 1);
        // printf("f[%d]=%d\n", s, f0[s]);
        ans1 += f0[s] * (bc[s] + 1ll);
    }
    ans1 %= P;
    for (int i = 1; i <= N; i ++) {
        ans2 = ans2 * i % P;
    }
    for (int i = P - 2; i; i >>= 1) {
        ans1 = i & 1 ? ans1 * ans2 % P : ans1;
        ans2 = ans2 * ans2 % P;
    }
    printf("%lld\n", ans1);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}