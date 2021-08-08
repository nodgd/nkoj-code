#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_M = 25 + 5;
const int MAX_2M = 1 << 25 | 5;

int N, M;
char is_prime[MAX_N];
int ps[MAX_N];
int f[MAX_2M];

int main() {
    scanf("%d", &N);
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            ps[i] = 1 << M;
            for (int j = i + i; j <= N; j += i) {
                is_prime[j] = 0;
                ps[j] |= 1 << M;
            }
            M ++;
        }
    }
    f[0] = 1;
    for (int s = 1; s < 1 << M; s ++) {
        for (int i = N; i >= 2; i --) {
            if ((s | ps[i]) == s) {
                f[s] = max(f[s], f[s ^ ps[i]] + i);
            }
        }
    }
    printf("%d\n", f[(1 << M) - 1]);
    if (1) {
        int s = (1 << M) - 1;
        while (s) {
            int k = 0;
            for (int i = N; i >= 2; i --) {
                if ((s | ps[i]) == s && f[s] == f[s ^ ps[i]] + i) {
                    k = i;
                    break;
                }
            }
            printf("s=%x, f=%d, k=%d\n", s, f[s], k);
            s ^= ps[k];
        }
    }
    return 0;
}