#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M, E;
int elast[MAX_N], dfn[MAX_N], low[MAX_N], dfn_, DCC;
struct Edge {
    int y, next;
} e[MAX_N];
stack<int> s;
int fath[MAX_N], son[MAX_N], bro[MAX_N], siz[MAX_N], f[MAX_N];
int ans1;
long long ans2;

void dfs_tarjan(int u, int fa) {
    dfn[u] = low[u] = ++ dfn_;
    s.push(u);
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (!dfn[v]) {
            dfs_tarjan(v, u);
            low[u] = min(low[u], low[v]);
        } else if (v != fa) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (fa && low[u] >= dfn[fa]) {
        int v = 0, c = N + ++ DCC;
        siz[c] = 1;
        bro[c] = son[fa];
        son[fa] = c;
        do {
            v = s.top();
            s.pop();
            siz[c] ++;
            bro[v] = son[c];
            son[c] = v;
        } while (!s.empty() && v != u);
    }
}
void dp1(int u) {
    for (int v = son[u]; v; v = bro[v]) {
        f[v] += u > N;
        f[u] += v > N;
        dp1(v);
    }
}
void dp2(int u) {
    for (int v = son[u]; v; v = bro[v]) {
        f[v] += u <= N && f[u] >= 2;
        f[u] += v <= N && f[v] >= 2;
        dp2(v);
    }
    if (u > N && f[u] == 1) {
        ans1 ++;
        ans2 *= siz[u] - 1;
    }
}

int main() {
    for (int Case = 1; scanf("%d", &M) && M; Case ++) {
        for (int i = 1, j = 2; i <= M; i ++) {
            int x, y;
            scanf("%d%d", &x, &y);
            N = max(N, max(x, y));
            e[j].y = y;
            e[j].next = elast[x];
            elast[x] = j ++;
            e[j].y = x;
            e[j].next = elast[y];
            elast[y] = j ++;
        }
        ans1 = 0, ans2 = 1;
        for (int i = 1; i <= N; i ++) {
            if (!dfn[i]) {
                int tmp_dfn = dfn_;
                int tmp_dcc = DCC;
                dfs_tarjan(i, 0);
                int n = dfn_ - tmp_dfn;
                if (n == 1) {
                    ans1 ++;
                } else if (DCC == tmp_dcc + 1) {
                    ans1 += 2;
                    ans2 *= n * (n - 1ll) >> 1;
                } else {
                    dp1(i);
                    dp2(i);
                }
            }
        }
        printf("Case %d: %d %lld\n", Case, ans1, ans2);
        for (int i = 1; i <= N; i ++) {
            elast[i] = dfn[i] = low[i] = 0;
        }
        for (int i = 1; i <= N + DCC; i ++) {
            fath[i] = son[i] = bro[i] = siz[i] = f[i] = 0;
        }
        dfn_ = DCC = ans1 = ans2 = N = M = E = 0;
    }
    return 0;
}