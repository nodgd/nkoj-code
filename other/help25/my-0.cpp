// 写个线性筛用来测试

#include <bits/stdc++.h>

using namespace std;

const long long MAX_N = 1e10 + 5;
long long n, m;
int mm, prime[10000000 + 5];
bitset<MAX_N> is_prime;
void euler_sieve() {
    is_prime.set();
    is_prime[0] = 0;
    is_prime[1] = 0;
    int t = sqrt(n);
    for (long long i = 2; i <= n; i ++) {
        if (is_prime[i]) {
            m ++;
            if (i <= t) prime[++ mm] = i;
        }
        for (int j = 1; j <= mm && i * prime[j] <= n; j ++) {
            is_prime[i * prime[j]] = 0;
            if (i % prime[j] == 0) break;
        }
    }
}

int main() {
    n = 1e11;
    euler_sieve();
    printf("%d\n", m);
    fprintf(stderr, "clock=%d\n", (int)clock());
    return 0;
}