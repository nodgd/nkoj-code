#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N;
char is_prime[MAX_N];
int pn, prime[MAX_N >> 3];
int mpq[MAX_N], f[MAX_N], ans;

int main() {
    scanf("%d", &N);
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            mpq[i] = i;
            f[i] = 2;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= N; j ++) {
            is_prime[k] = 0;
            if (i % prime[j]) {
                mpq[k] = prime[j];
                f[k] = f[i] * 2; 
            } else {
                mpq[k] = mpq[i] * prime[j];
                if (mpq[k] == k) {
                    f[k] = f[i] + 1;
                } else {
                    f[k] = f[k / mpq[k]] * f[mpq[k]];
                }
            }
        }
        ans += (f[i] - 1) * (N / i - 1);
    }
    printf("%d\n", ans);
    return 0;
}