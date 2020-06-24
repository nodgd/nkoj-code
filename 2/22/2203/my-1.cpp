#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int T, N, ans, v[26], s[MAX_N], f[MAX_N];
char a[MAX_N], b[MAX_N], ok[MAX_N];

int main() {
    scanf("%d", &T);
    for (int t = 1; t <= T; t ++) {
        for (int i = 0; i < 26; i ++) {
            scanf("%d", &v[i]);
        }
        scanf("%s", a + 1);
        N = strlen(a + 1);
        for (int i = 1; i <= N; i ++) {
            b[i] = a[N + 1 - i];
            s[i] = s[i - 1] + v[a[i] - 'a'];
        }

        f[1] = 0;
        for (int i = 2, j = 0; i <= N; i ++) {
            for (; j && a[i] != a[j + 1]; j = f[j]);
            j += a[i] == a[j + 1];
            f[i] = j;
        }
        for (int i = 1, j = 0; i <= N; i ++) {
            for (; j && b[i] != a[j + 1]; j = f[j]);
            j += b[i] == a[j + 1];
            for (; i == N && j; j = f[j]) {
                ok[j] |= 1;
            }
        }
        f[1] = 0;
        for (int i = 2, j = 0; i <= N; i ++) {
            for (; j && b[i] != b[j + 1]; j = f[j]);
            j += b[i] == b[j + 1];
            f[i] = j;
        }
        for (int i = 1, j = 0; i <= N; i ++) {
            for (; j && a[i] != b[j + 1]; j = f[j]);
            j += a[i] == b[j + 1];
            for (; i == N && j; j = f[j]) {
                ok[N - j + 1] |= 2;
            }
        }

        ans = 0;
        for (int i = 1; i < N; i ++) {
            if (ok[i] & ok[i + 1] >> 1) {
                ans = max(ans, s[N]);
                // printf("ans <- (%d,%d)(%d,%d) %d\n", 1, i, i + 1, N, s[N]);
            } else if (ok[i] & 1) {
                ans = max(ans, s[i]);
                // printf("ans <- (%d,%d) %d\n", 1, i, s[i]);
            } else if (ok[i + 1] & 2) {
                ans = max(ans, s[N] - s[i]);
                // printf("ans <- (%d,%d) %d\n", i + 1, N, s[N] - s[i]);
            }
            ok[i] = 0;
        }
        ok[N] = 0;
        printf("%d\n", ans);
    }
    return 0;
}