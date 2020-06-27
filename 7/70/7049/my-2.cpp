#include <bits/stdc++.h>

using namespace std;

int N, K, A, B;
int p[500000 + 5];
long long f[500000 + 5];

int main() {
    scanf("%d%d%d%d", &N, &K, &A, &B);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &p[i]);
    }
    sort(p + 1, p + 1 + N);
    for (int i = 1; i <= N; i ++) {
        f[i] = f[i - 1] + A;
        for (int j = i; j >= 1 && p[i] - p[j] <= K; j --) {
            f[i] = min(f[i], f[j - 1] + B);
        }
    }
    printf("%lld\n", f[N]);
    return 0;
}