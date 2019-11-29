#include <bits/stdc++.h>

using namespace std;

int main() {
    const int P = 2012;
    static int N, K;
    static int f[1000 + 5];
    scanf("%d%d", &N, &K);
    f[0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = min(K, i - 1); j > 0; j --) {
            f[j] = (f[j] * (j + 1) + f[j - 1] * (i - j)) % P;
        }
    }
    printf("%d\n", f[K]);
    return 0;
}