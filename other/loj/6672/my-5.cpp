#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int P = 998244353;
const int MAX_N = 100000 + 50;

int inv[MAX_N], ans[MAX_N];

/*
(n+3)*(n+K+2)*ans[n+3] = (n+K+1)*(n+K+2)*ans[n+2] + (5*n+3*K+6)*(n+1))*ans[n+1] + 3*n*(n+1)*ans[n]
Orz 题目上传者 KingSann 大神
*/

int main() {
    int N, K;
    scanf("%d%d", &N, &K);
    inv[1] = 1;
    for (int i = 2; i <= N + 10; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    ans[0] = 1;
    ans[1] = K - 1;
    ans[2] = 1ll * K * (K - 1) / 2 % P;
    for (int i = 0; i + 3 <= N - K + 1; i ++) {
        ans[i + 3] = (3ll * i * (i + 1) % P * ans[i] + (5ll * i + 3 * K + 6) * (i + 1) % P * ans[i + 1] + (i + K + 1ll) * (i + K + 2) % P * ans[i + 2]) % P * inv[i + 3] % P * inv[i + K + 2] % P;
    }
    printf("%d\n", ans[N - K + 1]);
    return 0;
}