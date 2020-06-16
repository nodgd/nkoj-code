#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
int a[MAX_N], c[MAX_N][2], fath[MAX_N];

void dfs_rev(int u) {
    swap(c[u][0], c[u][1]);
    if (c[u][0]) {
        dfs_rev(c[u][0]);
    }
    if (c[u][1]) {
        dfs_rev(c[u][1]);
    }
}
int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d%d", &a[i], &c[i][0], &c[i][1]);
        fath[c[i][0]] = i;
        fath[c[i][1]] = i;
    }
    fath[0] = 0;
    while (M --) {
        int op, u;
        scanf("%d%d", &op, &u);
        if (op == 1) {
            scanf("%d", &a[u]);
        } else if (op == 2) {
            dfs_rev(u);
        } else {
            int ok = 1;
            for (int v = u; fath[v] && ok; v = fath[v]) {
                if (v == c[fath[v]][0]) {
                    ok &= a[u] < a[fath[v]];
                } else {
                    ok &= a[u] > a[fath[v]];
                }
            }
            printf(ok ? "YES\n" : "NO\n");
        }
    }
    return 0;
}