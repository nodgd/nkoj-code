#include <bits/stdc++.h>
using namespace std;

const int N = 100 + 10, mod = 998244353;

int n, f[N][N], tmp[N], d[N], siz[N], pow2[N * N], inv[N * N], ans;
vector <int> to[N];

int Pow (int a, int k) {
    int res = 1;
    for (; k; a = 1ll * a * a % mod, k >>= 1)
        if (k & 1) res = 1ll * res * a % mod;
    return res;
}

void dfs (int u, int fa) {
    siz[u] = 1, f[u][0] = f[u][1] = Pow(2, mod - 2);
    if (d[u] == 1 && u != 1) return;
    for (auto v : to[u]) if (v != fa) {
        dfs(v, u);
        for (int i = 0; i <= siz[u] + siz[v]; i++) tmp[i] = 0;
        for (int i = 0; i <= siz[u]; i++)
            for (int j = 0; j <= siz[v]; j++) {
                if (!i) tmp[0] = (tmp[0] + 1ll * f[u][i] * f[v][j]) % mod;
                if (i) tmp[i + j] = (tmp[i + j] + 1ll * f[u][i] * f[v][j] % mod * inv[2 * i * j]) % mod;
                if (i) tmp[0] = (tmp[0] + 1ll * f[u][i] * f[v][j] % mod * (1 - inv[2 * i * j] + mod)) % mod;
            }
        siz[u] += siz[v];
        for (int i = 0; i <= siz[u]; i++) f[u][i] = tmp[i];
    }
}

int main () {

    scanf("%d", &n);
    for (int u, v, i = 1; i < n; i++) {
        scanf("%d%d", &u, &v), d[u]++, d[v]++;
        to[u].push_back(v), to[v].push_back(u);
    }

    pow2[0] = 1;
    for (int i = 1; i <= n * n; i++) pow2[i] = 2 * pow2[i - 1] % mod;
    inv[n * n] = Pow(pow2[n * n], mod - 2);
    for (int i = n * n - 1; i >= 0; i--) inv[i] = 2 * inv[i + 1] % mod;

    dfs(1, 0);

    for (int i = 1; i <= n; i++) ans = (ans + f[i][0]) % mod;
    printf("%lld\n", 1ll * ans * Pow(2, n * n) % mod);

    return 0;
}