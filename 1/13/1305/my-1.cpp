#include <bits/stdc++.h>

using namespace std;

int N, M;
int a[105];
long long f[105][25], ans;

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    a[0] = -1e9;
    f[0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int l = 1; l <= i && l <= M; l ++) {
            for (int j = i - 1; j >= 0; j --) {
                if (a[j] <= a[i]) {
                    f[i][l] += f[j][l - 1];
                }
            }
        }
        ans += f[i][M];
    }
    printf("%lld\n", ans);
    return 0;
}