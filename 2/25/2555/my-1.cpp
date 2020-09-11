#include <bits/stdc++.h>

using namespace std;

const int P = 10007;

int N, a[205][405], inv[P];

int main() {
    inv[1] = 1;
    for (int i = 2; i < P; i ++) {
        inv[i] = (P - P / i) * inv[P % i] % P;
    }
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%d", &a[i][N + j]);
        }
    }
    for (int i = 1, k, t; i <= N; i ++) {
        for (k = i; k <= N && !a[k][i]; k ++);
        if (k != i) {
            for (int j = N + N; j >= 1; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        t = inv[a[i][i]];
        for (int j = N + N; j >= i; j --) {
            a[i][j] = a[i][j] * t % P;
        }
        for (k = 1; k <= N; k ++) {
            if (k != i && (t = a[k][i])) {
                for (int j = N + N; j >= i; j --) {
                    a[k][j] = (a[k][j] - t * a[i][j] + P * P) % P;
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            printf("%d%c", a[i][N + j], j < N ? ' ' : '\n');
        }
    }
    return 0;
}