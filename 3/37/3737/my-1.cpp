#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 13 + 5;
const int MAX_2N = 1 << 13 | 5;
const int INF32 = 999999999;

int N, M, K, b[MAX_N];
char f[MAX_2N];

int main() {
    while (scanf("%d%d%d", &N, &M, &K) == 3) {
        for (int i = 1; i <= M; i ++) {
            scanf("%d", &b[i]);
        }
        for (int S = 0; S < 1 << N; S ++) {
            f[S] = 1;
        }
        for (int i = 1; i <= M; i ++) {
            int lik = 0;
            for (int j = 0, k; j < N; j ++) {
                scanf("%d", &k);
                lik |= k << j;
            }
            for (int S = (1 << N) - 1; S >= 0; S --) {
                f[S] &= b[i] == 0;
                for (int T = S; T > 0 && !f[S]; T = T - 1 & S) {
                    int ti = __builtin_popcount(T & lik) * K + __builtin_popcount(T & ~lik);
                    f[S] |= f[S ^ T] & ti >= b[i];
                }
            }
        }
        if (f[(1 << N) - 1]) {
            printf("YES\n");
        } else {
            printf("NO\n");
        }
    }
    return 0;
}