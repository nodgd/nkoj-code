#include <bits/stdc++.h>

using namespace std;

const int P = 772002;
const int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};

int n, m, ans;
char mp[9][9];

int K, U, pos[10][2];
int g[517], f[30][517];

void dp(int ty) {
    for (int x = 1; x <= n; x ++) {
        for (int y = 1; y <= m; y ++) {
            if (mp[x][y] == 'X') {
                pos[K][0] = x;
                pos[K][1] = y;
                K ++;
            }
        }
    }
    U = (1 << K) - 1;
    for (int S = U; S >= 1; S --) {
        for (int i = 0; i < K; i ++) {
            if (S >> i & 1) {
                g[S] ++;
                for (int d = 0; d < 8; d ++) {
                    int x = pos[i][0] + dx[d], y = pos[i][1] + dy[d];
                    if (mp[x][y] == '.') {
                        g[S] ++;
                        mp[x][y] = 'o';
                    }
                }
            }
        }
        for (int i = 0; i < K; i ++) {
            if (S >> i & 1) {
                for (int d = 0; d < 8; d ++) {
                    int x = pos[i][0] + dx[d], y = pos[i][1] + dy[d];
                    if (mp[x][y] == 'o') {
                        mp[x][y] = '.';
                    }
                }
            }
        }
    }
    f[0][0] = 1;
    for (int v = 0; v < n * m; v ++) {
        for (int S = 0; S < 1 << K; S ++) {
            if (f[v][S]) {
                f[v + 1][S] = (f[v + 1][S] + 1ll * f[v][S] * (n * m - g[U - S] - v)) % P;
                for (int i = 0; i < K; i ++) {
                    if (~S >> i & 1) {
                        f[v + 1][S | 1 << i] = (f[v + 1][S | 1 << i] + f[v][S]) % P;
                    }
                }
            }
        }
    }
    ans = (ans + P + ty * f[n * m][U]) % P;
    for (int i = 0; i < K; i ++) {
        pos[i][0] = 0, pos[i][1] = 0;
    }
    for (int S = 0; S < 1 << K; S ++) {
        g[S] = 0;
    }
    for (int v = 0; v <= n * m; v ++) {
        for (int S = 0; S < 1 << K; S ++) {
            f[v][S] = 0;
        }
    }
    K = U = 0;
}

void dfs(int x, int y, int k) {
    if (x > n) {
        return dp(k & 1 ? -1 : 1);
    } else if (y > m) {
        return dfs(x + 1, 1, k);
    }
    dfs(x, y + 1, k);
    if (mp[x][y] == '.') {
        int cnt = 0;
        for (int d = 0; d < 8 && !cnt; d ++) {
            cnt += mp[x + dx[d]][y + dy[d]] == 'X';
        }
        if (!cnt) {
            mp[x][y] = 'X';
            dfs(x, y + 1, k + 1);
            mp[x][y] = '.';
        }
    }
}

void solve() {
    for (int x = 1; x <= n; x ++) {
        scanf("%s", mp[x] + 1);
    }
    for (int x = 1; x <= n; x ++) {
        for (int y = 1; y <= m; y ++) {
            if (mp[x][y] == 'X') {
                int cnt = 0;
                for (int d = 0; d < 8 && !cnt; d ++) {
                    cnt += mp[x + dx[d]][y + dy[d]] == 'X';
                }
                if (cnt) {
                    printf("0\n");
                    return;
                }
            }
        }
    }
    ans = 0;
    dfs(1, 1, 0);
    printf("%d\n", ans);
}

int main() {
    for (int T = 1; scanf("%d%d", &n, &m) == 2; T ++) {
        printf("Case #%d: ", T);
        solve();
        memset(mp, 0, sizeof(mp));
    }
    return 0;
}