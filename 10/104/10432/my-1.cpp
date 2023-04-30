#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_M = 400000 + 5;
const int INF32 = 1e9;

int N, M, K, S;
vector<int> e[MAX_N];
int dis[MAX_N], gr[MAX_N], id[MAX_N], vis[MAX_N], vis_, q[MAX_N], qh, qt;
vector<vector<int>> res, ans;

void check(int x0, int y0) {
    for (int i = 1; i <= N; i ++) dis[i] = INF32, gr[i] = 0;
    dis[x0] = dis[y0] = qh = 0, qt = 2;
    gr[q[0] = x0] = 1, gr[q[1] = y0] = 0;
    S = 1;
    while (qh != qt) {
        int u = q[qh ++];
        for (int v: e[u]) {
            if (dis[v] > dis[u] + 1) {
                dis[v] = dis[u] + 1;
                gr[v] = gr[u];
                S += gr[v];
                if (S >= (int)ans[0].size()) return;
                q[qt ++] = v;
            }
        }
    }
    res.clear(), res.resize(1);
    for (int i = 1; i <= N; i ++) {
        if (!gr[i]) continue;
        res[0].push_back(i);
        id[i] = res[0].size();
    }
    S = res[0].size();
    if (N % S || S > (int)ans[0].size()) return;
    res.resize(K = N / S);
    for (int k = 1; k < K; k ++) {
        res[k].resize(S);
        for (int i = 0; i < S; i ++) {
            int u = res[k - 1][i], uu = 0;
            for (int v: e[u]) {
                if (!gr[v] && uu) return;
                if (!gr[v] && !uu) uu = v;
            }
            if (!uu || e[u].size() - (k > 1) != e[uu].size() - (k + 1 < K)) return;
            res[k][i] = uu, gr[uu] = k + 1, id[uu] = i + 1;
        }
        for (int i = 0; i < S; i ++) {
            vis_ ++;
            for (int v: e[res[k - 1][i]]) {
                if (gr[v] == k) {
                    vis[id[v]] = vis_;
                }
            }
            for (int v: e[res[k][i]]) {
                if (gr[v] == k + 1 && vis[id[v]] != vis_) {
                    return;
                }
            }
        }
    }
    ans = res;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1, j = 2, x, y; i <= M; i ++) {
        scanf("%d%d", &x, &y);
        e[x].push_back(y);
        e[y].push_back(x);
    }
    ans.resize(1);
    int x = 1;
    for (int i = 1; i <= N; i ++) {
        x = e[i].size() < e[x].size() ? i : x;
        ans[0].push_back(i);
    }
    for (int y: e[x]) check(x, y);
    K = ans.size(), S = ans[0].size();
    printf("%d %d\n", K, S);
    for (int i = 0; i < K; i ++) {
        for (int j = 0; j < S; j ++) {
            printf("%d%c", ans[i][j], j + 1 < S ? ' ' : '\n');
        }
    }
    return 0;
}