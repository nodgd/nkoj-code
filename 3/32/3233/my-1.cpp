#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 12 | 5;
const int P = 998244353;

int N, a[MAX_N];
int c[MAX_N][MAX_N];
int F[MAX_N], f[MAX_N], ans;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    fprintf(stderr, "clock=%d\n", clock());
    F[N] = 1;
    for (int i = N - 1; i >= 0; i --) {
        F[i] = (1ll * (F[i + 1] + 1) * (F[i + 1] + 1) - 1) % P;
    }
    for (int i = 0; i <= N; i ++) {
        c[i][0] = 1;
        c[i][i] = 1;
        for (int j = 1; j < i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            c[i][j] -= c[i][j] >= P ? P : 0;
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    for (int i = 0; i <= N; i ++) {
        for (int j = i; j <= N; j ++) {
            int tmp = 1ll * F[j] * c[N - i][j - i] % P;
            if (i - j & 1) {
                f[i] -= tmp;
                f[i] += f[i] < 0 ? P : 0;
            } else {
                f[i] += tmp;
                f[i] -= f[i] >= P ? P : 0;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= i; j ++) {
            ans = (ans + 1ll * j * a[i] * c[i - 1][j - 1] % P * f[j]) % P;
        }
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
