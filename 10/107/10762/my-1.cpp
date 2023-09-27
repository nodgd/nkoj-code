#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 5000 + 5;
const int P = 1000000007;

int N;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fac[MAX_N], ifac[MAX_N], inv[MAX_N];
int dep[MAX_N], cnt[MAX_N];
int ans, f[MAX_N][MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
void init_fac() {
    fac[0] = 1;
    for (int i = 1; i <= N; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    ifac[N] = power_mod(fac[N], P - 2);
    for (int i = N; i >= 1; i --) {
        ifac[i - 1] = 1ll * ifac[i] * i % P;
        inv[i] = 1ll * ifac[i] * fac[i - 1] % P;
    }
}
int comb(int a, int b) {
    if (a < 0 || b < 0 || a < b) return 0;
    return 1ll * fac[a] * ifac[b] % P * ifac[a - b] % P;
}
void dp(int u, int fa) {
    dep[u] = dep[fa] + 1;
    cnt[u] = 0;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dp(v, u);
            int *fu = f[u], *fv = f[v], *ff = f[0];
            if (dep[u] & 1) {
                for (int i = 0; i <= cnt[u]; i ++) {
                    fu[i] = comb(cnt[u], i) - fu[i];
                }
                for (int j = 0; j <= cnt[v]; j ++) {
                    fv[j] = comb(cnt[v], j) - fv[j];
                }
                for (int i = 0; i <= cnt[u]; i ++) {
                    for (int j = 0; j <= cnt[v]; j ++) {
                        ff[i + j] = (ff[i + j] + 1ll * fu[i] * fv[j]) % P;
                    }
                }
                cnt[u] += cnt[v];
                for (int i = 0; i <= cnt[u]; i ++) {
                    fu[i] = comb(cnt[u], i) - ff[i];
                    fu[i] += fu[i] < 0 ? P : 0;
                    ff[i] = 0;
                }
            } else {
                if (!cnt[u]) {
                    cnt[u] = cnt[v];
                    for (int i = 0; i <= cnt[u]; i ++) {
                        fu[i] = fv[i];
                    }
                } else {
                    for (int i = 0; i <= cnt[u]; i ++) {
                        for (int j = 0; j <= cnt[v]; j ++) {
                            ff[i + j] = (ff[i + j] + 1ll * fu[i] * fv[j]) % P;
                        }
                    }
                    cnt[u] += cnt[v];
                    for (int i = 0; i <= cnt[u]; i ++) {
                        fu[i] = ff[i];
                        ff[i] = 0;
                    }
                }
            }
        }
    }
    if (!cnt[u]) {
        cnt[u] = 1;
        f[u][0] = 0;
        f[u][1] = 1;
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    init_fac();
    dp(1, 0);
    for (int i = 1; i <= cnt[1]; i ++) {
        ans = (ans + 1ll * f[1][i] * fac[i] % P * fac[cnt[1] - i]) % P;
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}