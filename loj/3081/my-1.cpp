#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;
const int P = 998244353;

int N, K, S;
int f[MAX_N];
int inv[MAX_N];

int main() {
    scanf("%d%d", &N, &K);
    if (1) {
        int s, i;
        scanf("%d", &s);
        while (s --) {
            scanf("%d", &i);
            S |= 1 << i;
        }
        if (~S & 1) {
            printf("%d\n", N == 1 ? 1 : 0);
            return 0;
        }
    }
    inv[1] = 1;
    for (int i = 2; i <= N; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    f[0] = 1;
    for (int i = 1; i <= N; i ++) {
        f[i] = 0;
        if (S >> 1 & 1) {
            f[i] = f[i - 1];
        }
        if (S >> 2 & 1) {
            for (int j = 1, k; j <= (k = i - 1 - j); j ++) {
                if (j == k) {
                    f[i] = (f[i] + 1ll * f[j] * (f[j] + 1) / 2) % P;
                } else {
                    f[i] = (f[i] + 1ll * f[j] * f[k]) % P;
                }
            }
        }
        if (S >> 3 & 1) {
            for (int j = 1; j + j + j <= i - 1; j ++) {
                for (int k = j, l; k <= (l = i - 1 - j - k); k ++) {
                    if (j == l) {
                        f[i] = (f[i] + 1ll * f[j] * (f[j] + 1) % P * (f[j] + 2) % P * inv[6]) % P;
                    } else if (j == k) {
                        f[i] = (f[i] + 1ll * f[j] * (f[j] + 1) / 2 % P * f[l]) % P;
                    } else if (k == l) {
                        f[i] = (f[i] + 1ll * f[l] * (f[l] + 1) / 2 % P * f[j]) % P;
                    } else {
                        f[i] = (f[i] + 1ll * f[j] * f[k] % P * f[l]) % P;
                    }
                }
            }
        }
    }
    for (int i = 0; i <= N; i ++) {
        printf("f[%d]=%d\n", i, f[i]);
    }
        




}