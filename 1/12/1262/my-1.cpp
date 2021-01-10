#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 100000 + 5;
const int P = 1000000007;

i64 N, n, ans;
char is_prime[MAX_N];
int pn, prime[MAX_N / 5];
char mu[MAX_N];

int main() {
    scanf("%lld", &N);
    n = sqrt(N);
    for (int i = 2; i <= n; i ++) {
        is_prime[i] = 1;
    }
    mu[1] = 1;
    for (int i = 2; i <= n; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            mu[i] = -1;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= n; j ++) {
            is_prime[k] = false;
            if (i % prime[j]) {
                mu[k] = -mu[i];
            } else {
                mu[k] = 0;
                break;
            }
        }
    }
    for (i64 i = 1; i * i <= N; i ++) {
        if (mu[i]) {
            n = N / (i * i);
            i64 res = 0;
            for (i64 a = 1; a * a * a <= n; a ++) {
                res = (res + 1 + (n / (a * a) - a) * 3) % P;
                for (i64 b = a + 1; a * b * b <= n; b ++) {
                    res = (res + 3 + (n / (a * b) - b) * 6) % P;
                }
            }
            ans += mu[i] == 1 ? res : P - res;
        }
    }
    ans = ((N % P) * (N % P) - ans % P + P) % P ;
    printf("%lld\n", ans);
    return 0;
}