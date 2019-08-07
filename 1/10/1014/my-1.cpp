#include <cstdio>

typedef long long int64;

const int MAX_V = 25 + 5;
const int MAX_N = 10000 + 5;

int V, N;
int a[MAX_V];
int64 f[MAX_N];

int main() {
    scanf("%d%d", &V, &N);
    for (int i = 1; i <= V; i ++) {
        scanf("%d", &a[i]);
    }
    f[0] = 1;
    for (int i = 1; i <= V; i ++) {
        for (int j = a[i]; j <= N; j ++) {
            f[j] += f[j - a[i]];
        }
    }
    printf("%lld\n", f[N]);
    return 0;
}