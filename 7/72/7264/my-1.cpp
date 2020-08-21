#include <bits/stdc++.h>

using namespace std;

const int MAX_E = 1 << 15 | 5;
const int MAX_N = 5000000 + 5;

bool is_prime[MAX_E];
int pn, prime[MAX_E], cnt[MAX_E];
int L, R, N, val[MAX_N], sg[MAX_N];

void init_prime(int n) {
    for (int i = 2; i <= n; i ++) {
        is_prime[i] = true;
    }
    for (int i = 2; i <= n; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
        }
        for (int j = 1; j <= pn && i * prime[j] <= n; j ++) {
            is_prime[i * prime[j]] = false;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
}

int main() {
    scanf("%d%d", &L, &R);
    init_prime(sqrt(R));
    N = R - L;
    for (int i = 0; i <= N; i ++) {
        val[i] = L + i;
    }
    for (int i = 1, p = 2; i <= pn; p = prime[++ i]) {
        for (int x = ((L - 1) / p + 1) * p; x <= R; x += p) {
            int u = val[x - L], v = u / p, c = 0;
            for (; u == v * p; u = v, v /= p, c ++);
            val[x - L] = u, sg[x - L] += c;
        }
    }
    for (int i = 0, s = 0; i <= N; s = sg[i ++]) {
        sg[i] = sg[i] + (val[i] > 1) ^ s;
    }
    long long ans = (N + 2ll) * (N + 1ll) >> 1;
    cnt[0] = 1;
    for (int i = 0; i <= N; i ++) {
        ans -= cnt[sg[i]] ++;
    }
    printf("%lld\n", ans);
    return 0;
}