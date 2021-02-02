#include <bits/stdc++.h>

using namespace std;

const int MAX_K = 30000 + 5;
const int P = 998244353;

int K, N, a[MAX_K], b[MAX_K];

int main() {
    scanf("%d%d", &K, &N);
    for (int i = 1; i <= K; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= K; i ++) {
        scanf("%d", &b[i - 1]);
    }
    for (int i = 1; i <= K; i ++) {
        printf("a[%d]=%d\n", i, a[i]);
    }
    for (int i = K + 1; i <= N; i ++) {
        int t = 0;
        for (int j = 1; j <= K; j ++) {
            t = (t + 1ll * a[j] * b[K - j]) % P;
            a[j] = a[j + 1];
        }
        a[K] = t;
        printf("a[%d]=%d\n", i, t);
    }
    return 0;
}