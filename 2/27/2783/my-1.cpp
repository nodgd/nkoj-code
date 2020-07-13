#include <bits/stdc++.h>

using namespace std;

const int MAX_W = 500 + 5;
const int MAX_M = 250000 + 5;
const int INF32 = 1e9;
const int dx[] = {0, -1, 0, 1}, dy[] = {1, 0, -1, 0};

int N, W, H, pos[9], M, ans;
char mp[MAX_W][MAX_W];
int go[MAX_M][4];
int p[MAX_M], phead, ptail;
int q[MAX_M], qhead, qtail;
int lr[9][9], *f0, *f1, *f2;
int f[45][MAX_M];

inline int get_pos_id(int x, int y) {
    return (x - 1) * W + y;
}
int dfs_go(int x, int y, int d) {
    int id = get_pos_id(x, y);
    if (!go[id][d]) {
        int dd = mp[x][y] == 'A' ? d + 1 & 3 : mp[x][y] == 'C' ? d - 1 & 3 : d;
        int nx = x + dx[dd], ny = y + dy[dd];
        go[id][d] = M + 1;
        go[id][d] = mp[nx][ny] == 'x' ? id : dfs_go(nx, ny, dd);
    }
    return go[id][d];
}
void init_go() {
    for (int i = 0; i <= H + 1; i ++) {
        mp[i][0] = 'x';
        mp[i][W + 1] = 'x';
    }
    for (int j = 0; j <= W + 1; j ++) {
        mp[0][j] = 'x';
        mp[H + 1][j] = 'x';
    }
    for (int i = 1; i <= H; i ++) {
        for (int j = 1; j <= W; j ++) {
            for (int d = 0; d < 4; d ++) {
                if (mp[i][j] != 'x') {
                    dfs_go(i, j, d);
                }
            }
        }
    }
}

bool cmp_by_f0(int i, int j) {
    return f0[i] < f0[j];
}
void radix_sort(int n, int v) {
    static int cnt[MAX_M];
    for (int i = 0; i < n; i ++) cnt[f0[p[i]]] ++;
    for (int i = 1; i <= v; i ++) cnt[i] += cnt[i - 1];
    for (int i = n - 1; i >= 0; i --) q[-- cnt[f0[p[i]]]] = p[i];
    for (int i = 0; i <= v; i ++) cnt[i] = 0;
}
void dp() {
    for (int r = 0, k = 0; r < N; r ++) {
        for (int l = r; l >= 0; l --) {
            lr[l][r] = k ++;
        }
    }
    for (int r = 0; r < N; r ++) {
        for (int l = r; l >= 0; l --) {
            f0 = f[lr[l][r]];
            for (int i = 1; i <= M; i ++) {
                f0[i] = INF32;
            }
            qhead = qtail = 0;
            if (l == r) {
                f0[pos[l]] = 0;
                q[qhead ++] = pos[l];
            } else {
                for (int m = l; m < r; m ++) {
                    f1 = f[lr[l][m]];
                    f2 = f[lr[m + 1][r]];
                    for (int i = 1; i <= M; i ++) {
                        f0[i] = min(f0[i], f1[i] + f2[i]);
                    }
                }
                int v = 0;
                for (int i = 1; i <= M; i ++) {
                    if (f0[i] < INF32) {
                        v = max(v, f0[i]);
                        p[qhead ++] = i;
                    }
                }
                radix_sort(qhead, v);
            }
            phead = ptail = 0;
            while (qhead != qtail || phead != ptail) {
                int i = qhead != qtail && (phead == ptail || f0[q[qtail]] < f0[p[ptail]]) ? q[qtail ++] : p[ptail ++];
                for (int d = 0; d < 4; d ++) {
                    int j = go[i][d];
                    if (f0[j] > f0[i] + 1) {
                        f0[j] = f0[i] + 1;
                        p[phead ++] = j;
                    }
                }
            }
        }
    }
}
int main() {
    scanf("%d%d%d", &N, &W, &H);
    M = H * W;
    for (int i = 1; i <= H; i ++) {
        scanf("%s", mp[i] + 1);
        for (int j = 1; j <= W; j ++) {
            if ('1' <= mp[i][j] && mp[i][j] <= '9') {
                int k = mp[i][j] - '1';
                mp[i][j] = '.';
                pos[k] = get_pos_id(i, j);
            }
        }
    }
    init_go();
    dp();
    ans = INF32;
    f0 = f[lr[0][N - 1]];
    for (int i = 1; i <= M; i ++) {
        ans = min(ans, f0[i]);
    }
    printf("%d\n", ans == INF32 ? -1 : ans);
    return 0;
}