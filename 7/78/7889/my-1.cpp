#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

int init_range = 0;
char is_prime[5000000 + 5];
int pn, prime[5000000 + 5];
int mq[5000000 + 5], sd[5000000 + 5];

void init_sum_d(int n) {
    init_range = n;
    sd[1] = 1;
    for (int i = 2; i <= n; i ++) {
        is_prime[i] = 1;
        mq[i] = 1;
        sd[i] = 1;
    }
    for (int i = 2; i <= n; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            mq[i] = 1, sd[i] = 2;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= n; j ++) {
            is_prime[k] = 0;
            if (i % prime[j]) {
                mq[k] = 1, sd[k] = sd[i] * 2;
            } else {
                mq[k] = mq[i] + 1, sd[k] = sd[i] / mq[k] * (mq[k] + 1);
                break;
            }
        }
    }
    for (int i = 1; i <= n; i ++) {
        sd[i] += sd[i - 1];
    }
}

void get_sum_d(i64 &res, i64 l, i64 r) {
    if (r <= init_range) {
        res += sd[r] - sd[l];
        return;
    }
    for (i64 i = 1, ii; i <= r; i = ii + 1) {
        register i64 t = r / i;
        ii = r / t;
        if (i <= l) {
            int li = l / i;
            ii = min(ii, l / li);
            t -= li;
        }
        res += t * (ii - i + 1);
    }
}

int main() {
    i64 N, M, ans = 0;
    scanf("%lld%lld", &N, &M);
    if (N + M > 2e7) init_sum_d(5e6);
    for (i64 k = 1, kk; k <= N + M; k = kk + 1) {
        kk = N + M;
        i64 t = 1;
        if (k <= N) {
            register i64 tk = N / k;
            kk = min(kk, N / tk);
            t += tk;
        }
        if (k <= M) {
            register i64 tk = M / k;
            kk = min(kk, M / tk);
            t += tk;
        }
        i64 kr = min((N + M) / t, kk);
        if (k > kr) continue;
        get_sum_d(ans, k - 1, kr);
    }
    printf("%lld\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}