#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 1000000007;

int N, K;
char is_prime[MAX_N];
int pn, prime[MAX_N >> 2];
int phi[MAX_N];
int ans;

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 2; i <= K; i ++) {
        is_prime[i] = 1;
    }
    phi[1] = 1;
    for (int i = 2; i <= K; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            phi[i] = i - 1;
        }
        for (int j = 1, k; (k = i * prime[j]) <= K; j ++) {
            is_prime[k] = 0;
            if (i % prime[j]) {
                phi[k] = phi[i] * (prime[j] - 1);
            } else {
                phi[k] = phi[i] * prime[j];
                break;
            }
        }
        phi[i] += phi[i - 1];
        phi[i] -= phi[i] >= P ? P : 0;
    }
    for (int i = 1, ii; i <= K; i = ii + 1) {
        ans = (ans + 1ll * power_mod(K / i, N) * (phi[ii = K / (K / i)] - phi[i - 1] + P)) % P;
    }
    printf("%d\n", ans);
    return 0;
}