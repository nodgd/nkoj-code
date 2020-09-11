#include <bits/stdc++.h>

using namespace std;

const int P = 1000000007;

int N, a[10][10], b[10][10];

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
        for (int j = 1; j <= N; j ++) {
            char c = getchar();
            for (; c < '0'; c = getchar());
            c -= '0';
            if (i != j) {
                a[i][j] = -c;
                a[j][j] += c;
            }
        }
    }
    int ans = 0;
    for (int r = 1; r <= N; r ++) {
        int res = 1;
        for (int i = 1; i < N; i ++) {
            for (int j = 1; j < N; j ++) {
                b[i][j] = a[i + (i >= r)][j + (j >= r)];
                b[i][j] += b[i][j] < 0 ? P : 0;
            }
        }
        for (int i = 1; i < N; i ++) {
            int k = i;
            for (; k < N && !b[k][i]; k ++);
            if (k == N) {
                res = 0;
                break;
            }
            if (k != i) {
                for (int j = N - 1; j >= i; j --) {
                    swap(b[i][j], b[k][j]);
                }
            }
            res = 1ll * res * b[i][i] % P;
            int t = power_mod(b[i][i], P - 2);
            for (int j = N - 1; j >= i; j --) {
                b[i][j] = 1ll * b[i][j] * t % P;
            }
            for (k = i + 1; k < N; k ++) {
                if (b[k][i]) {
                    for (int j = N - 1; j >= i; j --) {
                        b[k][j] = (b[k][j] - 1ll * b[i][j] * b[k][i] + 1ll * P * P) % P;
                    }
                }
            }
        }
        ans = (ans + res) % P;
    }
    printf("%d\n", ans);
    return 0;
}