#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;

int N, M, V;
char a[MAX_N], b[MAX_N];
char f[MAX_N][MAX_N];

int main() {
    scanf("%s", a + 1);
    N = strlen(a + 1);
    for (int i = 1; i <= N; i ++) {
        a[i] -= '0';
        M += a[i];
    }
    for (V = 1; V < M; V <<= 1);
    V -= M;
    f[0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = 0, t; j <= V; j ++) {
            if (i >= 1 && j >= (t = 0)) {
                f[i][j] |= f[i - 1][j - t];
            }
            if (i >= 2 && j >= (t += a[i - 1])) {
                f[i][j] |= f[i - 2][j - t];
            }
            if (i >= 3 && j >= (t += a[i - 2] * 3)) {
                f[i][j] |= f[i - 3][j - t];
            }
        }
    }
    if (!f[N][V]) {
        V += M + V;
        for (int i = 1; i <= N; i ++) {
            for (int j = 0, t; j <= V; j ++) {
                if (i >= 1 && j >= (t = 0)) {
                    f[i][j] |= f[i - 1][j - t];
                }
                if (i >= 2 && j >= (t += a[i - 1])) {
                    f[i][j] |= f[i - 2][j - t];
                }
                if (i >= 3 && j >= (t += a[i - 2] * 3)) {
                    f[i][j] |= f[i - 3][j - t];
                }
                if (i >= 4 && j >= (t += a[i - 3] * 7)) {
                    f[i][j] |= f[i - 4][j - t];
                }
            }
        }
    }
    for (int i = N, j = V, t; i >= 1; ) {
        if (i < N) b[i] = '+';
        if (i >= 1 && j >= (t = 0) && f[i - 1][j - t]) {
            i -= 1, j -= t; continue;
        }
        if (i >= 2 && j >= (t += a[i - 1]) && f[i - 2][j - t]) {
            i -= 2, j -= t; continue;
        }
        if (i >= 3 && j >= (t += a[i - 2] * 3) && f[i - 3][j - t]) {
            i -= 3, j -= t; continue;
        }
        if (i >= 4 && j >= (t += a[i - 3] * 7) && f[i - 4][j - t]) {
            i -= 4, j -= t; continue;
        }
    }
    b[N] = 0;
    for (int i = 1; i <= N; i ++) {
        printf("%c", a[i] + '0');
        if (b[i]) printf("%c", b[i]);
    }
    printf("\n");
    return 0;
}