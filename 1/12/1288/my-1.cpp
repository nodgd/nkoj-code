#include <bits/stdc++.h>

using namespace std;

int N, S;
bitset<4000> f[105];

int main() {
    scanf("%d", &N);
    f[0][0] = 1;
    for (int i = 1, x; i <= N; i ++) {
        scanf("%d", &x);
        S += x;
        for (int j = min(i, N >> 1); j >= 1; j --) {
            f[j] |= f[j - 1] << x;
        }
    }
    for (int i = S >> 1; i >= 0; i --) {
        if (f[N >> 1][i]) {
            printf("%d %d\n", i, S - i);
            break;
        }
    }
    return 0;
}