#include <bits/stdc++.h>

using namespace std;

typedef double f64;

int N;
f64 a[15][15], x[15];

int main() {
    scanf("%d", &N);
    for (int i = 0; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            scanf("%lf", &a[i][j]);
            a[i][N + 1] += a[i][j] * a[i][j];
            a[i][j] = 2 * a[i][j];
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N + 1; j ++) {
            a[i][j] -= a[0][j];
        }
    }
    for (int i = 1; i <= N; i ++) {
        int k = i;
        f64 t = -1;
        for (int j = i; j <= N; j ++) {
            if (t < abs(a[j][i])) {
                t = abs(a[j][i]), k = j;
            }
        }
        if (k != i) {
            for (int j = N + 1; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        for (k = i + 1; k <= N; k ++) {
            t = a[k][i] / a[i][i];
            for (int j = N + 1; j >= i; j --) {
                a[k][j] -= a[i][j] * t;
            }
        }
    }
    for (int i = N; i >= 1; i --) {
        f64 t = x[i] = a[i][N + 1] / a[i][i];
        for (int k = i - 1; k >= 1; k --) {
            a[k][N + 1] -= t * a[k][i];
            a[k][i] = 0;
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%.3lf%c", x[i], i < N ? ' ' : '\n');
    }
    return 0;
}