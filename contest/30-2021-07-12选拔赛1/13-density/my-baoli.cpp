#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, Q;
int am[MAX_N], av[MAX_N];
vector<int> son[MAX_N];
int qk, qa;

void dfs(int u) {
    if (am[u] > am[qk]) {
        if (qa == -1) {
            qa = u;
        } else {
            long long t = 1ll * am[qa] * av[u] - 1ll * am[u] * av[qa];
            if (t < 0 || t == 0 && qa < u) qa = u;
        }
    }
    for (int v: son[u]) dfs(v);
}
int main() {
    scanf("%d%d", &N, &Q);
    scanf("%d%d", &am[0], &av[0]);
    for (int i = 1, fa; i < N; i ++) {
        scanf("%d%d%d", &fa, &am[i], &av[i]);
        son[fa].push_back(i);
    }
    for (; Q --; ) {
        scanf("%d", &qk);
        qa = -1, dfs(qk);
        printf("%d\n", qa);
    }
    return 0;
}