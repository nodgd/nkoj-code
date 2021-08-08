#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
const int MAX_R = 167167 + 5;
const int P = 1000000007;

int N, K, R;
int mr[MAX_N];
int f_[2][MAX_R], sf[MAX_R];

int main() {
    scanf("%d%d%d", &N, &K, &R);
    int MR = 0;
    if (N < K + K) {
        MR = (N - K + 1) * (N - K + 2) / 2;
    } else {
        MR = K * (K + 1) / 2 + (N - K - K + 1) * K;
    }
    if (R > MR) {
        printf("0\n");
    } else {
        sf[1] = 1;
        for (int i = 1; i <= K; i ++) {
            sf[1] = 1ll * sf[1] * i % P;
        }
        f_[K & 1][1] = sf[1];
        MR = 1;
        for (int i = K + 1; i <= N; i ++) {
            int tmr = MR + min(K, i - K + 1);
            tmr = min(tmr, R - N + i);
            for (int r = MR + 1; r <= tmr; r ++) {
                sf[r] = sf[r - 1];
            }
            MR = tmr;
            int* f = f_[i & 1];
            int* ff = f_[i & 1 ^ 1];
            for (int r = 0; r <= i - K; r ++) {
                f[r] = 0;
            }
            if (i < K + K) {
                for (int r = i - K + 1; r <= MR; r ++) {
                    f[r] = (2ll * (sf[r - 1] - sf[r - i + K - 1] + P) + 1ll * ff[r - i + K - 1] * (K + K - i)) % P;
                }
            } else {
                for (int r = i - K + 1; r <= MR; r ++) {
                    f[r] = (2ll * (sf[r - 1] - sf[r - K - 1] + P) + 1ll * ff[r - K] * (i - K - K)) % P;
                }
            }
            for (int r = 0; r <= i - K; r ++) {
                sf[r] = 0;
            }
            for (int r = i - K + 1; r <= MR; r ++) {
                sf[r] = sf[r - 1] + f[r];
                sf[r] -= sf[r] >= P ? P : 0;
            }
        }
        printf("%d\n", f_[N & 1][R]);
    }
    return 0;
}