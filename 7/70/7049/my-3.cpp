#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int N, K, A, B;
int p[MAX_N];
long long f[MAX_N];

int main() {
    scanf("%d%d%d%d", &N, &K, &A, &B);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &p[i]);
    }
    sort(p + 1, p + 1 + N);
    for (int i = 1; i <= N; i ++) {
        int j = lower_bound(p + 1, p + 1 + N, p[i] - K) - p;
        f[i] = min(f[i - 1] + A, f[j - 1] + B);
    }
    printf("%lld\n", f[N]);
    return 0;
}