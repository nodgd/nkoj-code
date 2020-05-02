#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;
const int P = 1000000007;

int N, M, D;
int fath[MAX_N], depth[MAX_N];
int f[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    f[1] = 1;
    for (int i = 2; i <= N; i ++) {
        scanf("%d", &fath[i]);
        depth[i] = depth[fath[i]] + 1;
        for (int j = min(M, i); j >= D; j --) {
            f[j] = (f[j - 1] + 1ll * f[j] * (j - depth[i])) % P;
        }
        D = D < depth[i] ? depth[i] : D;
    }
    int ans = 0;
    for (int j = D; j <= M; j ++) {
        ans = (ans + f[j]) % P;
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}