#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;

int N;
__int128_t f[MAX_N];

int main() {
    scanf("%d", &N);
    f[0] = f[1] = 1;
    for (int i = 2; i <= N; i ++) {
        f[i] = f[i - 1] + f[i - 2];
    }
    if (N <= 87) {
        printf("%lld\n", (long long) f[N]);
    } else {
        long long P = 1000000000000000000;
        printf("%lld%018lld\n", (long long) (f[N] / P), (long long) (f[N] % P));
    }
    return 0;
}