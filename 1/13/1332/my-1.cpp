#include <bits/stdc++.h>

using namespace std;

int N, M;
int a[205], b[205], f[205][205];
int ap[1 << 15], bp[1 << 15];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &b[i]);
    }
    for (int i = 1; i <= N; i ++) {
        ap[a[i]] = i;
        for (int j = 1; j <= M; j ++) {
            bp[b[j]] = j;
            f[i][j] = max(f[i - 1][j], f[i][j - 1]);
            if (a[i] != b[j] && ap[b[j]] && bp[a[i]]) {
                f[i][j] = max(f[i][j], f[ap[b[j]] - 1][bp[a[i]] - 1] + 1);
            }
        }
        for (int j = 1; j <= M; j ++) {
            bp[b[j]] = 0;
        }
    }
    printf("%d\n", f[N][M] << 1);
    return 0;
}