#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N;
char is_prime[MAX_N];
int pn, prime[MAX_N];
int mp[MAX_N], f[MAX_N];

int main() {
    N = 200000;
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            mp[i] = i;
            for (f[i] = 1; 1ll * f[i] * i <= N; f[i] *= i);
        }
        for (int j = 1; j <= pn && i * prime[j] <= N; j ++) {
            is_prime[i * prime[j]] = 0;
            if (i % prime[j] == 0) {
                mp[i * prime[j]] = prime[j];
                break;
            } else {
                mp[i * prime[j]] = mp[i];
            }
        }
        // printf("i=%d, isp=%d, mp=%d, f=%d\n", i, (int)is_prime[i], mp[i], f[i]);
    }
    for (int i = 2; i <= N; i ++) {
        int x = i, t = 0;
        while (x > 1) {
            int p = mp[x];
            t += f[p];
            while (x % p == 0) x /= p;
        }
        if (i > t) {
            printf("i=%d, t=%d, p=", i, t);
            for (x = i; x > 1; ) {
                int p = mp[x];
                printf("%d ", p);
                while (x % p == 0) x /= p;
            }
            printf("\n");
        }
    }
    return 0;
}