#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 50 + 5;
const int MAX_S = 2500 + 5;
const i64 INF64 = 1e18;

int N, M, S, W;
int va[MAX_N], vt[MAX_N], inq[MAX_N];
int ew[MAX_N][MAX_N], et[MAX_N][MAX_N];
i64 f[MAX_N][MAX_S];

int main() {
    scanf("%d%d%d", &N, &M, &S);
    for (int i = 1; i <= M; i ++) {
        int x, y, w, t;
        scanf("%d%d%d%d", &x, &y, &w, &t);
        ew[x][y] = w, et[x][y] = t;
        ew[y][x] = w, et[y][x] = t;
        W = max(W, w);
    }
    W *= N - 1;
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &va[i], &vt[i]);
        for (int w = 0; w <= W; w ++) {
            f[i][w] = INF64;
        }
    }
    for (int w = 0; w <= W && w <= S; w ++) {
        f[1][w] = 0;
    }
    queue<int> q;
    q.push(1);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        inq[u] = 0;
        for (int w = 0; w <= W; w ++) {
            int ww = min(w + va[u], W);
            f[u][ww] = min(f[u][ww], f[u][w] + vt[u]);
        }
        for (int w = W - 1; w >= 0; w --) {
            f[u][w] = min(f[u][w], f[u][w + 1]);
        }
        for (int v = 1; v <= N; v ++) {
            if (!ew[u][v]) continue;
            int upd = 0;
            for (int w = ew[u][v]; w <= W; w ++) {
                if (f[v][w - ew[u][v]] > f[u][w] + et[u][v]) {
                    upd = 1;
                    f[v][w - ew[u][v]] = f[u][w] + et[u][v];
                }
            }
            if (upd && !inq[v]) {
                inq[v] = 1;
                q.push(v);
            }
        }
    }
    for (int i = 2; i <= N; i ++) {
        printf("%lld\n", f[i][0]);
    }
    return 0;
}