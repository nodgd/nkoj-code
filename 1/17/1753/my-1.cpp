#include <bits/stdc++.h>

using namespace std;

int n, m, ans;
char mp[15][15];

int modify(int x, int y, int d) {
    int t = 0;
    for (int i = 1; i <= n; i ++) {
        t += mp[i][y] == 20;
        mp[i][y] += d;
        if (1 <= y - x + i && y - x + i <= m) {
            t += mp[i][y - x + i] == 20;
            mp[i][y - x + i] += d;
        }
        if (1 <= y + x - i && y + x - i <= m) {
            t += mp[i][y + x - i] == 20;
            mp[i][y + x - i] += d;
        }
    }
    for (int j = 1; j <= m; j ++) {
        t += mp[x][j] == 20;
        mp[x][j] += d;
    }
    return t;
}

void dfs(int c, int x, int y) {
    // printf("%d, %d, %d\n", c, x, y);
    if (x > n) {
        for (int i = 1; i <= n; i ++) {
            for (int j = 1; j <= m; j ++) {
                if (mp[i][j] == 20) {
                    return;
                }
            }
        }
        ans = 1;
        return;
    } else if (y > m) {
        dfs(c, x + 1, 1);
    } else {
        dfs(c, x, y + 1);
        if (ans) {
            return;
        }
        if (c > 0){ 
            if(modify(x, y, -1)) {
                // printf("+(%d,%d)\n", x, y);
                dfs(c - 1, x, y + 1);
                // if (ans) {
                //     printf("-(%d,%d)\n", x, y);
                // }
            }
            modify(x, y, 1);
        }
    }
}

int main() {
    int T = 0;
    while (scanf("%d%d", &n, &m) == 2 && n && m) {
        T ++;
        for (int i = 1; i <= n; i ++) {
            scanf("%s", mp[i] + 1);
            for (int j = 1; j <= m; j ++) {
                mp[i][j] = mp[i][j] == '.' ? 0 : 20;
            }
        }
        for (int i = 0; ; i ++) {
            // printf("::i=%d\n", i);
            dfs(i, 1, 1);
            if (ans) {
                printf("Case %d: %d\n", T, i);
                break;
            }
        }
        memset(mp, 0, sizeof(mp));
        ans = 0;
    }
    return 0;
}