#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10000 + 5;
const int MAX_M = 25 + 5;
const int MAX_2M = 1 << 25 | 5;

int N, M;
char is_prime[MAX_N];
int ps[MAX_N];
int f[MAX_2M], tf[MAX_2M];

int main() {
    scanf("%d", &N);
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            for (int j = i + i; j <= N; j += i) {
                is_prime[j] = 0;
            }
        }
    }
    for (int i = 2; i * i < N; i ++) {
        if (is_prime[i]) {
            ps[i] |= 1 << M;
            for (int j = i + i; j <= N; j += i) {
                ps[j] |= 1 << M;
            }
            M ++;
        }
    }
    
    f[0] = 1;
    for (int i = N; 1ll * i * i >= N; i --) {
        if (!is_prime[i]) continue;
        for (int j = 1; j * j < N; j ++) { 
            if (!is_prime[j]) continue;
            int x = i;
            while (1ll * x * j <= N) x *= j;
            int psx = ps[x];
            int s_ = (1 << M) - 1 - psx;
            int s = s_;
            do {
                tf[s | psx] = max(tf[s | psx], f[s] + x);
            } while ((s = s - 1 & s_) != s_);
        }
        for (int s = 0; s < 1 << M; s ++) f[s] = tf[s];
    }
    printf("%d\n", f[(1 << M) - 1]);
    return 0;
}