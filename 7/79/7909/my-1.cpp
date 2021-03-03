#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 1000000007;

int M, N, ans;
int f[MAX_N];

int main() {
    scanf("%d%d", &M, &N);
    f[0] = 1;
    for (int i = 1; i <= M && i * (i + 1) >> 1 <= N; i ++) {
        int n = N - (i * (i + 1) >> 1);
        if (i > 1) {
            for (register int j = i - 1; j <= n; j ++) {
                f[j] += f[j - i + 1], f[j] -= f[j] >= P ? P : 0;
            }
        }
        for (register int j = i; j <= n; j ++) {
            f[j] += f[j - i], f[j] -= f[j] >= P ? P : 0;
        }
        ans += f[n], ans -= ans >= P ? P : 0;
    }
    printf("%d\n", ans);
    return 0;
}