#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_M = 500 + 5;
const int P = 1000000007;

int N, M, ans;
struct Edge {
    int x, y, z;
    bool operator < (const Edge &e) const {
        return x < e.x;
    }
} e[MAX_M];
int ei[MAX_N], fath[MAX_N];

int get_fath(int u) {
    return u == fath[u] ? u : fath[u] = get_fath(fath[u]);
}
void check() {
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i < N; i ++) {
        int j = ei[i];
        int y = get_fath(e[j].y);
        int z = get_fath(e[j].z);
        if (y == z) {
            return;
        }
        fath[y] = z;
    }
    ans = 1ll * ans * e[ei[N - 1]].x % P;
}
void dfs(int i, int ec) {
    if (i > M) {
        if (ec == N) {
            check();
        }
        return;
    }
    dfs(i + 1, ec);
    if (ec < N) {
        ei[ec] = i;
        dfs(i + 1, ec + 1);
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].z);
    }
    sort(e + 1, e + 1 + M);
    ans = 1;
    dfs(1, 1);
    printf("%d\n", ans);
    return 0;
}