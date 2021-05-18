#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, siz[MAX_N];
vector<int> e[MAX_N], ans;

void dfs(int u, int fa) {
    int ms = 0;
    siz[u] = 1;
    for (int v: e[u]) {
        if (v != fa) {
            dfs(v, u);
            siz[u] += siz[v];
            ms = ms < siz[v] ? siz[v] : ms;
        }
    }
    ms = ms < N - siz[u] ? N - siz[u] : ms;
    if (ms << 1 <= N) ans.push_back(u);
}
int main() {
    scanf("%d", &N);
    for (int i = 1, x, y; i < N; i ++) {
        scanf("%d%d", &x, &y);
        e[x].push_back(y), e[y].push_back(x);
    }
    dfs(1, 0);
    sort(ans.begin(), ans.end());
    for (int x: ans) printf("%d\n", x);
    return 0;
}