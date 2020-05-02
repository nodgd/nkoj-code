#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;
const int P = 1000000007;

int N, M, D;
int fath[MAX_N], depth[MAX_N];
int f[MAX_N][MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    f[1][1] = 1;
    for (int i = 2; i <= N; i ++) {
        scanf("%d", &fath[i]);
        depth[i] = depth[fath[i]] + 1;
        D = D < depth[i] ? depth[i] : D;
        for (int j = D; j <= i && j <= M; j ++) {
            f[i][j] = (f[i - 1][j - 1] + 1ll * f[i - 1][j] * (j - depth[i])) % P;
        }
    }
    int ans = 0;
    for (int j = D; j <= M; j ++) {
        ans = (ans + f[N][j]) % P;
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}