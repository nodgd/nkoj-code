#include <bits/stdc++.h>

using namespace std;

int N, P;
char s[75];
int a[75][75], x[75];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
void gauss() {
    for (int i = 1, k; i <= N; i ++) {
        for (k = i; k <= N && !a[k][i]; k ++);
        if (i != k) {
            for (int j = N + 1; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        for (k = i + 1; k <= N; k ++) {
            if (a[k][i]) {
                for (int j = N + 1; j >= i; j --) {
                    a[k][j] = (a[k][j] * a[i][i] - a[i][j] * a[k][i] + P * P) % P;
                }
            }
        }
    }
    for (int i = N; i >= 1; i --) {
        x[i] = a[i][N + 1] * power_mod(a[i][i], P - 2) % P;
        for (int k = i - 1; k >= 1; k --) {
            a[k][N + 1] = (a[k][N + 1] - x[i] * a[k][i] + P * P) % P;
        }
    }
}

int main() {
    scanf("%d%s", &P, s + 1);
    N = strlen(s + 1);
    for (int i = 1; i <= N; i ++) {
        a[i][1] = 1;
        for (int j = 2; j <= N; j ++) {
            a[i][j] = a[i][j - 1] * i % P;
        }
        a[i][N + 1] = s[i] == '*' ? 0 : s[i] - 'a' + 1;
    }
    gauss();
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", x[i], i < N ? ' ' : '\n');
    }
    return 0;
}