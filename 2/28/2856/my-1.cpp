#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_M = 1000000 + 5;
const int P = 10007;

int N, M, m[MAX_N];
bool is_prime[MAX_M];
int pn, prime[MAX_M / 10];
int phi[MAX_M], sphi[MAX_M];

int main() {
    scanf("%d", &N);
    M = 1e9;
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &m[i]);
        M = min(M, m[i]);
    }
    for (int i = 2; i <= M; i ++) {
        is_prime[i] = true;
    }
    phi[1] = 1;
    for (int i = 2; i <= M; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            phi[i] = i - 1;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= M; j ++) {
            is_prime[k] = false;
            if (i % prime[j]) {
                phi[k] = phi[i] * (prime[j] - 1);
            } else {
                phi[k] = phi[i] * prime[j];
                break;
            }
        }
    }
    for (int i = 1; i <= M; i ++) {
        sphi[i] = (sphi[i - 1] + phi[i]) % P;
    }
    int ans = 0;
    for (int i = 1, ii; i <= M; i = ii + 1) {
        ii = M;
        for (int j = 1; j <= N; j ++) {
            ii = min(ii, m[j] / (m[j] / i));
        }
        int t = 1;
        for (int j = 1; j <= N; j ++) {
            t = 1ll * m[j] / i * t % P;
            assert(t >= 0);
        }
        t = t * (sphi[ii] - sphi[i - 1] + P) % P;
        ans += t, ans -= ans >= P ? P : 0;
    }
    printf("%d\n", ans);
    return 0;
}