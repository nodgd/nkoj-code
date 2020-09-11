#include <bits/stdc++.h>

using namespace std;

const int P = 1000000007;

int N, a[105][105], ans;

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        a[i][i] = 3;
        a[i][i < N ? i + 1 : 1] = -1;
        a[i][i > 1 ? i - 1 : N] = -1;
    }
    ans = 1;
    for (int i = 1, k; i <= N; i ++) {
        for (k = i; k <= N && !a[k][i]; k ++);
        if (k > N) {
            ans = 0;
            break;
        }
        if (k != i) {
            for (int j = N; j >= 1; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        ans = 1ll * ans * a[i][i] % P;
        int t = power_mod(a[i][i], P - 2);
        for (int j = N; j >= i; j --) {
            a[i][j] = 1ll * a[i][j] * t % P;
        }
        for (k = i + 1; k <= N; k ++) {
            if (t = a[k][i]) {
                for (int j = N; j >= i; j --) {
                    a[k][j] = (a[k][j] - 1ll * a[i][j] * t + 1ll * P * P) % P;
                }
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}