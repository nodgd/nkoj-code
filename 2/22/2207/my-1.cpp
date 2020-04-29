//HDU的多组数据
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 16000 + 5;
const int MAX_M = 40000 + 5;

int N, M;
int ex[MAX_M], ey[MAX_M], enext[MAX_M], elast[MAX_N];
int onext[MAX_M], olast[MAX_N];
int dfn_, dfn[MAX_N], low[MAX_N], SCC, scc[MAX_N];
int st[MAX_N], st_top, in_st[MAX_N];
int ans[MAX_N], ans_;

void add_edge(int &j, int x, int y) {
    ex[j] = x;
    ey[j] = y;
    enext[j] = elast[x];
    elast[x] = j ++;
}

void dfs_tarjan(int u) {
    low[u] = dfn[u] = ++ dfn_;
    in_st[u] = 1;
    st[st_top ++] = u;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!dfn[v]) {
            dfs_tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (in_st[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        SCC ++;
        do {
            int v = st[-- st_top];
            scc[v] = SCC;
            in_st[v] = 0;
        } while (st[st_top] != u);
    }
}

bool dfs_forward(int u) {
    if (ans[u]) {
        return ans[u] == 1;
    }
    ans[u] = 1;
    st[st_top ++] = u;
    for (int j = elast[u]; j; j = enext[j]) {
        if (!dfs_forward(ey[j])) {
            return false;
        }
    }
    return true;
}
void dfs_backward(int u) {
    ans[u] = -1;
    for (int j = olast[u]; j; j = onext[j]) {
        if (!ans[ex[j]]) {
            dfs_backward(ex[j]);
        }
    }
}

bool twosat() {
    for (int i = 1; i <= N << 1; i ++) {
        if (!dfn[i]) {
            dfs_tarjan(i);
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (scc[i * 2 - 1] == scc[i * 2]) {
            return false;
        }
    }
    for (int i = 1; i <= N << 1; i ++) {
        elast[i] = 0;
    }
    for (int j = 1; j <= M << 1; j ++) {
        ex[j] = scc[ex[j]];
        ey[j] = scc[ey[j]];
        if (ex[j] != ey[j]) {
            enext[j] = elast[ex[j]];
            elast[ex[j]] = j;
            onext[j] = olast[ey[j]];
            olast[ey[j]] = j;
        }
    }
    for (int i = 1; i <= N; i ++) {
        int x = scc[i * 2 - 1];
        int y = scc[i * 2];
        if (ans[x] || ans[y]) {
            ans[x] = ans[x] ? ans[x] : -ans[y];
            ans[y] = ans[y] ? ans[y] : -ans[x];
        } else {
            ans[y] = -1;
            if (dfs_forward(x)) {
                dfs_backward(y);
            } else {
                while (st_top --) {
                    ans[st[st_top]] = 0;
                }
                ans[y] = 1;
                ans[x] = -1;
                dfs_forward(y);
                dfs_backward(x);
            }
        }
    }
    return true;
} 

int main() {
    while (scanf("%d%d", &N, &M) == 2) {
        for (int i = 1, j = 1, x, y; i <= M; i ++) {
            scanf("%d%d", &x, &y);
            add_edge(j, x, y & 1 ? y + 1 : y - 1);
            add_edge(j, y, x & 1 ? x + 1 : x - 1);
        }
        if (twosat()) {
            for (int i = 1; i <= N << 1; i ++) {
                if (ans[scc[i]] == 1) {
                    printf("%d\n", i);
                }
            }
        } else {
            printf("NIE\n");
        }

        for (int i = 1; i <= N << 1; i ++) {
            elast[i] = 0;
            olast[i] = 0;
            ans[i] = 0;
            dfn[i] = 0;
        }
        dfn_ = 0;
        SCC = 0;
        st_top = 0;
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}