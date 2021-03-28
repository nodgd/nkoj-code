#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;
const int MAX_K = 500 + 5;
const int P = 1000000007;

char N_[MAX_N];
int N, K, ans, a[MAX_K];

int f(int x) {
    int y = 0;
    for (int i = K - 1; i >= 0; i --) {
        y = (1ll * y * x + a[i]) % P;
    }
    return y;
}

int main() {
    scanf("%s%d", N_, &K);
    for (int i = 0; i < K; i ++) {
        scanf("%d", &a[i]);
    }
    for (char *p = N_; *p; p ++) N = N * 2 + (*p - '0');
    for (int i = 0; i < N; i ++) {
        if (__builtin_popcount(i) & 1) {
            ans += f(i), ans -= ans >= P ? P : 0;
        }
    }
    printf("%d\n", ans);
    return 0;
}