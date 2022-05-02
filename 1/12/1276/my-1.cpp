#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 5000 + 5;
const i64 INF64 = 1e18;

int N, M;
int a[MAX_N];
i64 f[4][MAX_N];

int main() {
    scanf("%d%d", &M, &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N, greater<int>());
    for (int i = 3; i <= N; i ++) {
        for (int j = 1; j <= M && j * 3 <= i; j ++) {
            f[i & 3][j] = f[i - 2 & 3][j - 1] + (a[i] - a[i - 1]) * (a[i] - a[i - 1]);
            if (j * 3 <= i - 1) {
                f[i & 3][j] = min(f[i & 3][j], f[i - 1 & 3][j]);
            }
        }
    }
    printf("%lld\n", f[N & 3][M]);
    return 0;
}