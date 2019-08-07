#include <cstdio>

typedef long long int64;

const int MAX_N = 60 + 5;
const int MAX_M = 10 + 5;

int N, M;
int64 f[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    f[0] = 1;
    for (int i = 1; i <= N + 1; i ++) {
        for (int j = 0; j < M && j < i; j ++) {
            f[i] += f[i - 1 - j];
        }
    }
    printf("%lld\n", f[N + 1]);
    return 0;
}