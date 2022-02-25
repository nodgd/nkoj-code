#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;

int N, root;
int a[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], siz[MAX_N], dep[MAX_N], deg[MAX_N];
int dfn[MAX_N][2], dfn_, id[MAX_N];
pair<int,int> node[MAX_SEG];
int erase_cnt;
vector<int> ans;

void dfs_init(int u, int fa) {
    fath[u] = fa, siz[u] = 1, dep[u] = dep[fa] + 1;
    dfn[u][0] = ++ dfn_, id[dfn_] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_init(v, u);
        }
    }
    dfn[u][1] = dfn_;
}

void segment_update(int i) {
    node[i] = max(node[i << 1], node[i << 1 | 1]);
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i] = make_pair(a[id[l]], l);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
void segment_erase(int i, int l, int r, int mp) {
    if (l == r) {
        node[i].first = 0;
        return;
    }
    int mid = l + r >> 1;
    mp <= mid ? 
    segment_erase(i << 1, l, mid, mp) :
    segment_erase(i << 1 | 1, mid + 1, r, mp);
    segment_update(i);
}
pair<int,int> segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i];
    }
    int mid = l + r >> 1;
    pair<int,int> res(0, 0), tmp;
    if (ql <= mid) {
        tmp = segment_query(i << 1, l, mid, ql, qr);
        res = max(res, tmp);
    }
    if (mid + 1 <= qr) {
        tmp = segment_query(i << 1 | 1, mid + 1, r, ql, qr);
        res = max(res, tmp);
    }
    return res;
}
void erase_node(int u) {
    erase_cnt ++;
    a[u] = 0;
    segment_erase(1, 1, N, dfn[u][0]);
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        if (!root || a[root] < a[i]) root = i;
    }
    for (int i = 1, j = 2; i < N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        deg[x] ++, deg[y] ++;
    }
    dfs_init(root, 0);
    segment_build(1, 1, N);

    ans.push_back(a[root]);
    erase_node(root);
    for (int x = root; erase_cnt < N; ) {
        pair<int,int> res = segment_query(1, 1, N, dfn[x][0], dfn[x][1]);
        int y = id[res.second];
        if (x == root) {
            ans.push_back(res.first);
        }
        for (int u = y; a[u]; u = fath[u]) {
            erase_node(u);
        }
        if (siz[y] > 1) {
            x = y;
        } else {
            x = root;
        }
    }
    long long Ans = 0;
    for (int t: ans) {
        Ans += t;
    }
    if (deg[root] > 1 && ans.size() > 2) {
        Ans -= ans[1];
    }
    printf("%lld\n", Ans);
    return 0;
}