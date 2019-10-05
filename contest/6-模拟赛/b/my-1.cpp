#include <bits/stdc++.h>

using namespace std;

const int MAX_K = 100000 + 5;
const int P = 998244353;

int inv[MAX_K], co[MAX_K];

void init(int K) {
    inv[1] = 1;
    for (int i = 2; i <= K; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    co[0] = 1;
    for (int i = 1; i <= K; i ++) {
        co[i] = 1ll * co[i - 1] * i % P * inv[i + 1 >> 1] % P;
    }
}

int main() {
    int T, N, M, K;
    init(100000);
    scanf("%d", &T);
    while (T --) {
        scanf("%d%d%d", &N, &M, &K);
        int ans = co[K];
        for (int n = 2; n <= N; n ++) {
            int t = 0, c = 1, nn = (n - 1) * K;
            for (int i = 0; i <= K; i ++) {
                t = (t + 1ll * co[K - i] * c) % P;
                c = 2ll * c * (nn + i) % P * inv[1 + i] % P;
            }
            ans = 1ll * ans * t % P;
        }
        printf("%d\n", ans);
    }
    return 0;
}