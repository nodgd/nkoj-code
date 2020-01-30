#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;
const int MAX_N2 = 80000 + 5;

int N, M, n, ans;
char a[MAX_N][MAX_N], b[MAX_N][MAX_N];
int vis[MAX_N2][3], f[MAX_N][MAX_N];

void dfs(int i, int j, int k) {
    if (~b[i][j] & k) {
        return;
    }
    b[i][j] ^= k;
    n ++;
    vis[n][0] = i;
    vis[n][1] = j;
    vis[n][2] = k;
    if (k == 1) {
        dfs(i - 1, j - 1, 4);
        dfs(i - 1, j    , 8);
        dfs(i    , j - 1, 8);
        dfs(i    , j    , 4);
        dfs(i    , j + 1, 8);
        dfs(i + 1, j    , 8);
        dfs(i + 1, j + 1, 4);
    } else if (k == 2) {
        dfs(i + 1, j - 1, 8);
        dfs(i + 1, j    , 4);
        dfs(i    , j - 1, 4);
        dfs(i    , j    , 8);
        dfs(i    , j + 1, 4);
        dfs(i - 1, j    , 4);
        dfs(i - 1, j + 1, 8);
    } else if (k == 4) {
        dfs(i - 1, j - 1, 1);
        dfs(i - 1, j    , 2);
        dfs(i    , j - 1, 2);
        dfs(i    , j    , 1);
        dfs(i    , j + 1, 2);
        dfs(i + 1, j    , 2);
        dfs(i + 1, j + 1, 1);
    } else {
        dfs(i + 1, j - 1, 2);
        dfs(i + 1, j    , 1);
        dfs(i    , j - 1, 1);
        dfs(i    , j    , 2);
        dfs(i    , j + 1, 1);
        dfs(i - 1, j    , 1);
        dfs(i - 1, j + 1, 2);
    }
}

int counting() {
    for (int i = 1; i <= n; i ++) {
        int x = vis[i][0];
        int y = vis[i][1];
        int k = vis[i][2];
        if (k == 1) {
            f[x - 1][y - 1] ++;
            f[x][y] ++;
        } else if (k == 2) {
            f[x - 1][y] ++;
            f[x][y - 1] ++;
        } else if (k == 4) {
            f[x - 1][y - 1] --;
            f[x][y] --;
        } else {
            f[x - 1][y] --;
            f[x][y - 1] --;
        }
    }
    int res = 0;
    for (int i = 1; i <= n; i ++) {
        int x = vis[i][0];
        int y = vis[i][1];
        res += abs(f[x - 1][y - 1]);
        f[x - 1][y - 1] = 0;
        res += abs(f[x][y - 1]);
        f[x][y - 1] = 0;
        res += abs(f[x - 1][y]);
        f[x - 1][y] = 0;
        res += abs(f[x][y]);
        f[x][y] = 0;
    }
    res = abs(res) >> 1;
    res += !res;
    return res;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i] + 1);
        for (int j = 1; j <= M; j ++) {
            if (a[i][j] == '\\' || a[i][j] == 'X') {
                b[i][j] |= 1;
            }
            if (a[i][j] == '/' || a[i][j] == 'X') {
                b[i][j] |= 2;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i] + 1);
        for (int j = 1; j <= M; j ++) {
            if (a[i][j] == '\\' || a[i][j] == 'X') {
                b[i][j] |= 4;
            }
            if (a[i][j] == '/' || a[i][j] == 'X') {
                b[i][j] |= 8;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            for (int k = 0; k < 4; k ++) {
                if (b[i][j] & 1 << k) {
                    n = 0;
                    dfs(i, j, 1 << k);
                    ans += counting();
                }
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}