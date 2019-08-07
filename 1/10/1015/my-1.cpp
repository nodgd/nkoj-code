#include <cstdio>

const int MAX_N = 39 + 5;
const int MAX_S = 390 + 5;

int N, S;
long long f[MAX_S];

int main() {
    scanf("%d", &N);
    S = N * (N + 1) >> 1;
    if (S & 1) {
        printf("%d\n", 0);
    } else {
        S >>= 1;
        f[0] = 1;
        for (int i = 1; i <= N; i ++) {
            for (int j = S; j >= i; j --) {
                f[j] += f[j - i];
            }
        }
        printf("%d\n", f[S] >> 1);
    }
    return 0;
}