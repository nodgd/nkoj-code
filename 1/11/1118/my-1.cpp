#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;

int N;
vector<int> edge[MAX_N];
int dfn[MAX_N], dfn_, low[MAX_N], ins[MAX_N], scc;
stack<int> st;

void dfs_tarjan(int u) {
    low[u] = dfn[u] = ++ dfn_;
    st.push(u), ins[u] = 1;
    for (int v: edge[u]) {
        if (!dfn[v]) {
            dfs_tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (ins[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) scc ++;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        for (int x; scanf("%d", &x) && x;) {
            edge[i].push_back(x);
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (!dfn[i]) {
            dfs_tarjan(i);
        }
    }
    printf("%d\n", scc);
    return 0;
}