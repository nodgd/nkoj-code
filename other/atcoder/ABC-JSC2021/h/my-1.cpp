#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;

int N, M;
i64 ans1, ans2;
int go[MAX_N], co[MAX_N];
int cir[MAX_N], n, ver[MAX_N], cid[MAX_N];
i64 cs[MAX_N];
int trs[MAX_N], trb[MAX_N];
// int gro[MAX_N];
int anc[MAX_N], dep[MAX_N], fa[MAX_N][21], w[MAX_N];

void find_circle() {
    int s;
    for (s = 1; ; s = go[s]) {
        if (cir[s]) break;
        cir[s] = 1;
    }
    memset(cir, 0, sizeof(cir));
    for (int u = s; ; u = go[u]) {
        if (cir[u]) break;
        cir[u] = 1;
        ver[++ n] = u;
        cid[u] = n;
        cs[n] = cs[n - 1] + co[u];
        // printf("%d,", u);
    }
    // printf("\n");
}
void dfs(int u, int fa_) {
    fa[u][0] = fa_;
    for (int j = 1; j <= 20; j ++) {
        fa[u][j] = fa[fa[u][j - 1]][j - 1];
    }
    for (int v = trs[u]; v; v = trb[v]) {
        dep[v] = dep[u] + 1;
        anc[v] = anc[u];
        dfs(v, u);
    }
}
int get_lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int j = 20; j >= 0; j --) {
        if (fa[x][j] && dep[fa[x][j]] >= dep[y]) {
            x = fa[x][j];
        }
    }
    for (int j = 20; j >= 0; j --) {
        if (fa[x][j] && fa[y][j] && fa[x][j] != fa[y][j]) {
            x = fa[x][j];
            y = fa[y][j];
        }
    }
    return x == y ? x : fa[x][0];
}
void dfs_tree_ans(int u) {
    for (int v = trs[u]; v; v = trb[v]) {
        dfs_tree_ans(v);
        w[u] += w[v];
    }
    if (w[u] && !cir[u]) {
        ans1 += co[u];
    }
}

vector<int> ally[MAX_N];
struct SegmentNode {
    i64 cov, sum;
} node[MAX_SEG];
inline void segment_update(int i, int l, int r) {
    node[i].sum = node[i].cov ? cs[r] - cs[l - 1] : l == r ? 0 : node[i << 1].sum + node[i << 1 | 1].sum;
}
void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    // if (l == 1 && r == n) {
    //     printf("        modify: ml=%d, mr=%d, mv=%d\n", ml, mr, mv);
    // }
    if (ml <= l && r <= mr) {
        node[i].cov += mv;
        segment_update(i, l, r);
        return;
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    segment_update(i, l, r);
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &go[i], &co[i]);
    }
    find_circle();
    for (int i = 1; i <= N; i ++) {
        if (!cir[i]) {
            trb[i] = trs[go[i]];
            trs[go[i]] = i;
        }
    }
    // for (int i = 1; i <= n; i ++) {
    //     printf("i=%d, ver=%d, cs=%lld\n", i, ver[i], cs[i]);
    // }
    for (int i = 1; i <= n; i ++) {
        anc[ver[i]] = ver[i];
        dfs(ver[i], 0);
    }
    // for (int i = 1; i <= N; i ++) {
    //     printf("i=%d, anc=%d, dep=%d\n", i, anc[i], dep[i]);
    // }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        if (anc[x] == anc[y]) {
            int z = get_lca(x, y);
            // printf(":: x=%d, y=%d, z=%d\n", x, y, z);
            w[x] ++, w[y] ++, w[z] -= 2;
        } else {
            w[x] ++, w[anc[x]] --;
            w[y] ++, w[anc[y]] --;
            x = anc[x], y = anc[y];
            if (cid[x] > cid[y]) swap(x, y);
            // printf("push: x=%d, y=%d\n", x, y);
            ally[x].push_back(y);
            ally[y].push_back(x);
            segment_modify(1, 1, n, cid[x], cid[y] - 1, 1);
        }
    }
    for (int i = 1; i <= n; i ++) {
        dfs_tree_ans(ver[i]);
    }
    // printf("tree_ans = %lld\n", ans1);
    ans2 = node[1].sum;
    // printf("init: ans2=%lld\n", ans2);
    for (int i = 1; i < n; i ++) {
        int x = ver[i];
        for (int y: ally[x]) {
            // printf("    i=%d, ref x=%d,y=%d\n", i, x, y);
            if (cid[x] < cid[y]) {
                segment_modify(1, 1, n, cid[x], cid[y] - 1, -1);
                segment_modify(1, 1, n, cid[y], n, 1);
                if (1 < cid[x]) segment_modify(1, 1, n, 1, cid[x] - 1, 1);
            } else {
                segment_modify(1, 1, n, cid[x], n, -1);
                if (1 < cid[y]) segment_modify(1, 1, n, 1, cid[y] - 1, -1);
                segment_modify(1, 1, n, cid[y], cid[x] - 1, 1);
            }
        }
        // printf("i=%d: node[1].sum=%lld\n", i, node[1].sum);
        ans2 = min(ans2, node[1].sum);
    }
    printf("%lld\n", ans1 + ans2);
    return 0;
}