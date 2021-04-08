
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;
const int MAX_K = 500 + 5;
const int P = 1000000007;

char N_[MAX_N];
int N, K, a[MAX_K], ans;
int c[MAX_K], sc[MAX_K], co[MAX_K][MAX_K];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%s%d", N_ + 1, &K);
    N = strlen(N_ + 1);
    for (int i = 0; i < K; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 0; i <= K; i ++) {
        co[i][0] = 1;
        for (int j = 1; j <= i; j ++) {
            co[i][j] = co[i - 1][j - 1] + co[i - 1][j];
            co[i][j] -= co[i][j] >= P ? P : 0;
        }
    }
    c[0] = 1;
    for (int n = 0, n2 = 1; n < N && n < K; n ++, n2 <<= 1, n2 -= n2 >= P ? P : 0) {
        if (N_[N - n] == '1') {
            for (int i = K - 1; i >= 0; i --) {
                int t = 0;
                for (int j = i, nt = 1; j >= 0; j --, nt = 1ll * nt * n2 % P) {
                    t = (t + 1ll * sc[j] * nt % P * co[i][j]) % P;
                }
                sc[i] = c[i] - t, sc[i] += sc[i] < 0 ? P : 0;
            }
        }
        for (int i = K - 1; i >= 0; i --) {
            for (int j = i, nt = 1; j >= 0; j --, nt = 1ll * nt * n2 % P) {
                c[i] = (c[i] - 1ll * c[j] * nt % P * co[i][j]) % P;
            }
            c[i] += c[i] < 0 ? P : 0;
        }
    }
    int pre_c = 0, pre_n = 0, all_n = 0;
    for (int n = N - 1; n >= 0; n --) {
        pre_c += N_[N - n] == '1' && n >= K;
        pre_n = pre_n << 1 | (N_[N - n] - '0' && n >= K);
        pre_n -= pre_n >= P ? P : 0;
        all_n = all_n << 1 | N_[N - n] - '0';
        all_n -= all_n >= P ? P : 0;
    }
    pre_c = pre_c & 1 ? -1 : 1;
    for (int i = K - 1; i >= 0; i --) {
        int t = 0;
        for (int j = i, nt = 1; j >= 0; j --, nt = 1ll * nt * pre_n % P) {
            t = (t + 1ll * sc[j] * nt % P * co[i][j]) % P;
        }
        sc[i] = t * pre_c, sc[i] += sc[i] < 0 ? P : 0;
    }
    for (int i = 0; i < K; i ++) {
        c[i] = 0;
        for (int j = 0; j < i; j ++) {
            c[i] = (c[i] + 1ll * c[j] * co[i + 1][j]) % P;
        }
        c[i] = 1ll * (power_mod(all_n, i + 1) - c[i] + P) * power_mod(i + 1, P - 2) % P;
    }
    for (int i = 0, t; i < K; i ++) {
        t = c[i] - sc[i], t += t < 0 ? P : 0;
        t += t & 1 ? P : 0, t >>= 1;
        ans = (ans + 1ll * a[i] * t) % P;
    }
    printf("%d\n", ans);
    return 0;
}