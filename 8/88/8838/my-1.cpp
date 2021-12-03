#include <bits/stdc++.h>

using namespace std;

const int P = 1000000007;

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
int main() {
    int N, M, K;
    scanf("%d%d%d", &N, &M, &K);
    if (N > M + K) printf("0\n"), exit(0);
    int a = 1, b = 1, f = 1;
    for (int i = 1; i <= N + M; i ++) {
        f = 1ll * f * i % P;
        if (i == N) a = 1ll * a * f % P;
        if (i == M) a = 1ll * a * f % P;
        if (i == N - K - 1) b = 1ll * b * f % P;
        if (i == M + K + 1) b = 1ll * b * f % P; 
    }
    if (K == N) b = 0;
    a = power_mod(a, P - 2);
    b = power_mod(b, P - 2);
    f = 1ll * f * (a - b + P) % P;
    printf("%d\n", f);
    return 0;
}