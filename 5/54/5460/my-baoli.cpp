#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N, K;
char is_prime[MAX_N];
int pn, prime[MAX_N / 8];
int phi[MAX_N], minp[MAX_N];
int sphi[MAX_N];

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    phi[1] = 1, minp[1] = 1;
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            phi[i] = i - 1;
            minp[i] = i;
        }
        for (int j = 1; j <= pn && i * prime[j] <= N; j ++) {
            is_prime[i * prime[j]] = 0;
            minp[i * prime[j]] = prime[j];
            if (i % prime[j]) {
                phi[i * prime[j]] = phi[i] * (prime[j] - 1);
            } else {
                phi[i * prime[j]] = phi[i] * prime[j];
                break;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        sphi[i] = sphi[i - 1] + phi[i];
    }
    int ans = 0;
    for (int i = 2, ii, t; i <= N; i = ii + 1) {
        t = N / i, ii = N / t;
        int a = 0;
        for (int k = i; k <= ii; k ++) {
            int x = k / minp[k], y = 1;
            for (int j = 1; j <= K; j ++) y *= x;
            a += y;
        }
        int b = sphi[t] * 2 - 1;
        ans += a * b;
        printf("i=(%d,%d],a=%d,   t=%d,b=%d, ans=%d\n", i - 1, ii, a, t, b, ans);
    }
    printf("%u\n", ans);
    return 0;
}