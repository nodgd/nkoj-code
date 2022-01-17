#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

typedef long long i64;
struct Point {
    int x, y;
};
int N;
Point p[MAX_N], O;
vector<int> e[MAX_N];
int sz[MAX_N], vp[MAX_N];

bool cmp_by_p(int i, int j) {
    return 1ll * (p[i].x - O.x) * (p[j].y - O.y) - 1ll * (p[j].x - O.x) * (p[i].y - O.y) > 0;
}
void dfs1(int u, int fa) {
    sz[u] = 1;
    for (int v: e[u]) {
        if (v != fa) {
            dfs1(v, u);
            sz[u] += sz[v];
        }
    }
} 
void dfs2(int u, int fa, int id[], int n) {
    int k = id[-- n];
    vp[u] = k;
    O = p[k];
    sort(id, id + n, cmp_by_p);
    for (int v: e[u]) {
        if (v != fa) {
            n -= sz[v];
            dfs2(v, u, id + n, sz[v]);
        }
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i < N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        e[x].push_back(y);
        e[y].push_back(x);
    }
    static int id[MAX_N];
    for (int i = 0; i < N; i ++) {
        scanf("%d%d", &p[i].x, &p[i].y);
        p[i].x ++, p[i].y ++;
        id[i] = i;
    }
    sort(id, id + N, cmp_by_p);
    dfs1(0, 0);
    dfs2(0, 0, id, N);
    for (int x = 0; x < N; x ++) {
        for (int y: e[x]) {
            if (x < y) {
                printf("%d %d\n", vp[x], vp[y]);
            }
        }
    }
    return 0;
}