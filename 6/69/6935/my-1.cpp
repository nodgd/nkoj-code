#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 400 + 5;
const int INF32 = 998244353;

int N, h[MAX_N];
int Rt, ls[MAX_N], rs[MAX_N];
int st[MAX_N], st_top;

int c[MAX_N][MAX_N];
int siz[MAX_N];
int f[MAX_N][MAX_N], g[MAX_N][MAX_N], tf[MAX_N], tg[MAX_N];

void dp(int u, int hf) {
    if (ls[u]) dp(ls[u], h[u]);
    if (rs[u]) dp(rs[u], h[u]);
    siz[u] = siz[ls[u]] + siz[rs[u]] + 1;
    f[u] = malloc_2d(h[u] - hf, siz[u]);
    g[u] = malloc_2d(h[u] - hf, siz[u]);
    for (int i1 = 0; i1 <= siz[ls[u]]; i1 ++) {

    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &h[i]);
        for (; st_top && h[st[st_top]] > h[i]; st_top --) {
            rs[st[st_top]] = ls[i];
            ls[i] = st[st_top];
        }
        st[++ st_top] = i;
    }
    for (; st_top; st_top --) {
        rs[st[st_top]] = Rt;
        Rt = st[st_top];
    }
    for (int i = 0; i <= N; i ++) {
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            c[i][j] -= c[i][j] >= P ? P : 0;
        }
    }
    dp(Rt, 0);
    int ans = 0;
    for (int i = 0; i <= N; i ++) {
        ans += f[Rt][0][i], ans -= ans >= P ? P : 0;
    }
    printf("%d\n", ans)
    return 0;
}