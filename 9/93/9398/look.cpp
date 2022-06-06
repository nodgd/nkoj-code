#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, Q;
int son[MAX_N], bro[MAX_N];
int D, dep[MAX_N], deg[MAX_N];
int qk[MAX_N], qx[MAX_N];

void dfs(int u) {
    D = max(D, dep[u]);
    for (int v = son[u]; v; v = bro[v]) {
        deg[u] ++;
        dep[v] = dep[u] + 1;
        dfs(v);
    }
}
void check_case_1() {
    scanf("%d%d", &N, &Q);
    for (int i = 1, fa; i <= N; i ++) {
        scanf("%d", &fa);
        bro[i] = son[fa], son[fa] = i;
    }
    dep[son[0]] = 1;
    dfs(son[0]);
    for (int i = 1; i <= N; i ++) {
        if (deg[i] != 0 && deg[i] != 2) return;
        if (deg[i] == 0 && dep[i] != D) return; 
    }
    printf("ok1,");
}

void check_case_3() {
    long long ks = 0;
    for (int i = 1; i <= Q; i ++) {
        scanf("%d%d", &qk[i], &qx[i]);
        if (qk[i] == 1) ks += i;
    }
    if (ks != 1) return;
    printf("ok3,");
}

namespace CASE2 {
    int N, Q;
    int fath[MAX_N];
    vector<int> son[MAX_N];
    int root, mi[MAX_N];
    int dfn[MAX_N], dfn_, ver[MAX_N];

    void dfs1(int u) {
        mi[u] = u;
        for (int v: son[u]) {
            dfs1(v);
            mi[u] = min(mi[u], mi[v]);
        }

    }
    bool cmp_by_mi(int i, int j) {
        return mi[i] < mi[j];
    }
    void dfs2(int u) {
        sort(son[u].begin(), son[u].end(), cmp_by_mi);
        for (int v: son[u]) {
            dfs2(v);
        }
        dfn[u] = ++ dfn_;
        ver[dfn_] = u;
    }

    void check_case_2() {
        scanf("%d%d", &N, &Q);
        for (int i = 1, fa; i <= N; i ++) {
            scanf("%d", &fath[i]);
            son[fath[i]].push_back(i);
        }
        root = son[0][0];
        dfs1(root);
        dfs2(root);
        set<int> p;
        for (int i = 1; i <= N; i ++) {
            p.insert(i);
        }
        for (int i = 1; i <= Q; i ++) {
            int op, x;
            scanf("%d%d", &op, &x);
            if (op == 1) {
                for (int j = 1; j <= x; j ++) {
                    p.erase(p.begin());
                }
            } else {
                int y = fath[x];
                if (!p.count(dfn[y])) return;
                p.insert(dfn[x]);
            }
        }
        printf("ok2,");
    }
}
using CASE2::check_case_2;

int main(int argc, char* argv[]) {
    freopen(argv[1], "r", stdin);
    freopen(argv[2], "w", stdout);
    check_case_1();
    check_case_3();
    fseek(stdin, 0, SEEK_SET);
    check_case_2();

    return 0;
}