#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2500 + 5;
const int MAX_M = 25000 + 5;
const int INF32 = 1e9;
const int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};

int n, m;
char a[55][55], c[MAX_N];
int N, id[55][55], dis[MAX_N], ans;
int E, elast[MAX_N], ey[MAX_M], enext[MAX_M];
vector<int> nei;

void dfs(int x, int y, int k) {
    id[x][y] = k;
    for (int i = 0; i < 4; i ++) {
        int nx = x + dx[i], ny = y + dy[i];
        if (a[nx][ny] == a[x][y] && !id[nx][ny]) {
            dfs(nx, ny, k);
        } else if (a[nx][ny] == (a[x][y] ^ 1) && id[nx][ny]) {
            nei.push_back(id[nx][ny]);
        }
    }
}
void add_edge(int x, int y) {
    ey[++ E] = y;
    enext[E] = elast[x];
    elast[x] = E;
    ey[++ E] = x;
    enext[E] = elast[y];
    elast[y] = E;
}
void bfs(int x) {
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF32;
    }
    dis[x] = 1;
    queue<int> q;
    q.push(x);
    int res = 1;
    while (!q.empty()) {
        x = q.front();
        q.pop();
        for (int j = elast[x]; j; j = enext[j]) {
            int y = ey[j];
            if (dis[y] > dis[x] + 1) {
                dis[y] = dis[x] + 1;
                q.push(y);
                if (c[y] == '1' && (res = dis[y]) >= ans) {
                    return;
                }
            }
        }
    }
    ans = res;
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i ++) {
        scanf("%s", a[i] + 1);
        for (int j = 1; j <= m; j ++) {
            ans += a[i][j] == '1';
        }
    }
    if (ans == 0) {
        printf("0\n");
        return 0;
    }
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= m; j ++) {
            if (!id[i][j]) {
                c[++ N] = a[i][j];
                dfs(i, j, N);
                sort(nei.begin(), nei.end());
                nei.resize(unique(nei.begin(), nei.end()) - nei.begin());
                for (int y: nei) {
                    add_edge(N, y);
                }
                nei.clear();
            }
        }
    }
    ans = INF32;
    for (int i = 1; i <= N; i ++) {
        bfs(i);
    }
    printf("%d\n", ans);
    return 0;
}