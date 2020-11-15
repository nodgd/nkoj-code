#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10000000 + 5;

char is_prime[MAX_N];
int pn, prime[MAX_N >> 3];
int A, B, f[MAX_N];
long long ans;


int main() {
    scanf("%d%d", &A, &B);
    for (int i = 2; i <= B; i ++) {
        is_prime[i] = 1;
        f[i] = 1;
    }
    for (int i = 2; i <= B; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            f[i] = i;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= B; j ++) {
            is_prime[k] = 0;
            if (i % prime[j] == 0) {
                f[k] = f[i];
                break;
            }
        }
    }
    for (int i = A; i <= B; i ++) {
        ans += f[i];
    }
    printf("%lld\n", ans);
    return 0;
}