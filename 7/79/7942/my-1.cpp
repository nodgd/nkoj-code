#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 2000 + 5;

int N, K;
struct Edge {
    int y, z, next;
} e[MAX_N << 1];
int elast[MAX_N], siz[MAX_N];
i64 f[MAX_N][MAX_N];

void dp(int u, int fa) {
    i64 *fu = f[u], *fv, z, t;
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa) {
            dp(v, u);
            siz[u] += siz[v], fv = f[v], z = e[j].z;
            for (int i = min(siz[u], K); i >= 0; i --) {
                for (int j = max(0, i - siz[u] + siz[v]), jr = min(i, siz[v]); j <= jr; j ++) {
                    fu[i] = max(fu[i], fu[i - j] + fv[j] + (j * (K - j) + (siz[v] - j) * (N - K - siz[v] + j)) * z);
                }
            }
        }
    }
    for (int i = ++ siz[u]; i >= 1; i --) {
        fu[i] = max(fu[i], fu[i - 1]);
    }
}

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        e[j].y = y, e[j].z = z, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].z = z, e[j].next = elast[y], elast[y] = j ++;
    }
    dp(1, 0);
    printf("%lld\n", f[1][K]);
    return 0;
}